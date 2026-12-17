#include "GameSaveManager.h"

#include <stdexcept>
#include <vector>

#include "core/abilities/area_strike/AreaStrikeAbility.h"
#include "core/abilities/heal/HealAbility.h"
#include "core/abilities/ranged_strike/RangedStrikeAbility.h"
#include "core/abilities/teleport/TeleportAbility.h"
#include "core/game/base/Game.h"
#include "core/game/difficulty/ModifierFactory.h"
#include "core/game/level_strategies/endless/EndlessLevelStrategy.h"
#include "core/game/level_strategies/file/FileLevelStrategy.h"
#include "core/game/level_strategies/random_finite/RandomFiniteLevelStrategy.h"
#include "core/inventory/Inventory.h"
#include "core/serialization/toml/TomlParser.h"

std::string GameSaveManager::difficultyToString(Difficulty diff) {
  switch (diff) {
    case Difficulty::Easy:
      return "easy";
    case Difficulty::Normal:
      return "normal";
    case Difficulty::Hard:
      return "hard";
  }
  return "easy";
}

Difficulty GameSaveManager::stringToDifficulty(const std::string& str) {
  if (str == "easy") return Difficulty::Easy;
  if (str == "normal") return Difficulty::Normal;
  if (str == "hard") return Difficulty::Hard;
  throw std::runtime_error("Unknown difficulty in save file: " + str);
}

std::string GameSaveManager::levelModeToString(LevelMode mode) {
  switch (mode) {
    case LevelMode::RandomFinite:
      return "random_finite";
    case LevelMode::Endless:
      return "endless";
    case LevelMode::FixedFile:
      return "fixed_file";
  }
  return "random_finite";
}

LevelMode GameSaveManager::stringToLevelMode(const std::string& str) {
  if (str == "random_finite") return LevelMode::RandomFinite;
  if (str == "endless") return LevelMode::Endless;
  if (str == "fixed_file") return LevelMode::FixedFile;
  throw std::runtime_error("Unknown level_mode in save file: " + str);
}

std::string GameSaveManager::gameStateToString(GameState state) {
  switch (state) {
    case GameState::InProgress:
      return "in_progress";
    case GameState::Victory:
      return "victory";
    case GameState::Defeat:
      return "defeat";
  }
  return "in_progress";
}

GameState GameSaveManager::stringToGameState(const std::string& str) {
  if (str == "in_progress") return GameState::InProgress;
  if (str == "victory") return GameState::Victory;
  if (str == "defeat") return GameState::Defeat;
  throw std::runtime_error("Unknown game_state in save file: " + str);
}

std::shared_ptr<IAbility> GameSaveManager::createAbilityByIdAndLevel(
    const std::string& id, int level) {
  if (level < 1 || level > 50) {
    throw std::runtime_error("Invalid ability level: " + std::to_string(level));
  }

  std::shared_ptr<IAbility> ability;
  if (id == "area_strike") {
    ability = std::make_shared<AreaStrikeAbility>();
  } else if (id == "ranged_strike") {
    ability = std::make_shared<RangedStrikeAbility>();
  } else if (id == "heal") {
    ability = std::make_shared<HealAbility>();
  } else if (id == "teleport") {
    ability = std::make_shared<TeleportAbility>();
  } else {
    throw std::runtime_error("Unknown ability id: " + id);
  }

  for (int i = 1; i < level; ++i) {
    ability->upgrade();
  }
  return ability;
}

void GameSaveManager::serializeRobot(TomlDocument& doc,
                                     const std::string& prefix,
                                     const Robot& robot) const {
  const Stats& st = robot.getStats();
  doc.setInt(prefix, "x", robot.getPosition().getX());
  doc.setInt(prefix, "y", robot.getPosition().getY());
  doc.setInt(prefix, "hp", st.getHp());
  doc.setInt(prefix, "max_hp", st.getMaxHp());
  doc.setInt(prefix, "attack", st.getAttack());
  doc.setInt(prefix, "energy", st.getEnergy());
  doc.setInt(prefix, "max_energy", st.getMaxEnergy());
  doc.setInt(prefix, "exp", st.getExp());
  doc.setInt(prefix, "exp_to_next_rank", st.getExpToNextRank());
  doc.setInt(prefix, "rank", st.getRank());
  doc.setInt(prefix, "speed", st.getSpeed());
  doc.setInt(prefix, "current_mp", st.getCurrentMP());
  doc.setInt(prefix, "sight_range", st.getSightRange());
  doc.setInt(prefix, "pending_rank_ups", robot.getPendingRankUps());

  const auto& abilities = robot.getAbilities();
  doc.setInt(prefix, "ability_count", static_cast<int>(abilities.size()));
  for (size_t i = 0; i < abilities.size(); ++i) {
    const std::string abSec = prefix + ".ability." + std::to_string(i);
    doc.setString(abSec, "id", abilities[i]->getId());
    doc.setInt(abSec, "level", abilities[i]->getLevel());
  }

  const auto& statuses = robot.getStatuses();
  doc.setInt(prefix, "status_count", static_cast<int>(statuses.size()));
  for (size_t i = 0; i < statuses.size(); ++i) {
    statusSerializer_.serialize(doc, prefix + ".status." + std::to_string(i),
                                *statuses[i]);
  }
}

Robot GameSaveManager::deserializeRobot(const TomlDocument& doc,
                                        const std::string& prefix, Team team,
                                        const Grid& grid) const {
  const auto x = doc.getInt(prefix, "x");
  const auto y = doc.getInt(prefix, "y");
  const auto hp = doc.getInt(prefix, "hp");
  const auto maxHp = doc.getInt(prefix, "max_hp");
  const auto atk = doc.getInt(prefix, "attack");
  const auto en = doc.getInt(prefix, "energy");
  const auto maxEn = doc.getInt(prefix, "max_energy");
  const auto exp = doc.getInt(prefix, "exp");
  const auto expNext = doc.getInt(prefix, "exp_to_next_rank");
  const auto rank = doc.getInt(prefix, "rank");
  const auto speed = doc.getInt(prefix, "speed");
  const auto mp = doc.getInt(prefix, "current_mp");
  const auto sight = doc.getInt(prefix, "sight_range");

  if (!x || !y || !hp || !maxHp || !atk || !en || !maxEn || !exp || !expNext ||
      !rank || !speed || !mp || !sight) {
    throw std::runtime_error("Missing required robot fields in " + prefix);
  }

  const Position pos(*x, *y);
  if (!grid.isValidPosition(pos) || !grid.getCell(pos).isWalkable()) {
    throw std::runtime_error("Robot position invalid or blocked in " + prefix);
  }

  const Stats stats(*hp, *maxHp, *atk, *en, *maxEn, *exp, *expNext, *rank,
                    *speed, *mp, *sight);

  Robot robot(pos, stats, team);
  robot.setPendingRankUps(doc.getInt(prefix, "pending_rank_ups").value_or(0));

  const int abCount = doc.getInt(prefix, "ability_count").value_or(0);
  if (abCount < 0 || abCount > 16) {
    throw std::runtime_error("Invalid ability_count in " + prefix);
  }
  for (int i = 0; i < abCount; ++i) {
    const std::string abSec = prefix + ".ability." + std::to_string(i);
    const auto id = doc.getString(abSec, "id");
    const auto lvl = doc.getInt(abSec, "level");
    if (!id || !lvl) {
      throw std::runtime_error("Invalid ability entry in " + abSec);
    }
    robot.addAbility(createAbilityByIdAndLevel(*id, *lvl));
  }

  const int stCount = doc.getInt(prefix, "status_count").value_or(0);
  if (stCount < 0 || stCount > 64) {
    throw std::runtime_error("Invalid status_count in " + prefix);
  }
  for (int i = 0; i < stCount; ++i) {
    robot.addStatus(statusSerializer_.deserialize(
        doc, prefix + ".status." + std::to_string(i)));
  }

  return robot;
}

void GameSaveManager::serializeGrid(TomlDocument& doc, const Grid& grid) const {
  int cellStatusIdx = 0;
  for (int y = 0; y < grid.getHeight(); ++y) {
    for (int x = 0; x < grid.getWidth(); ++x) {
      const Cell& cell = grid.getCell(Position(x, y));
      const std::string cSec =
          "cell." + std::to_string(x) + "_" + std::to_string(y);
      doc.setBool(cSec, "walkable", cell.isWalkable());
      doc.setInt(cSec, "cost", cell.getMovementCost());
      doc.setInt(cSec, "vis", static_cast<int>(cell.getVisibility()));

      const auto& cStatuses = cell.getStatuses();
      doc.setInt(cSec, "status_count", static_cast<int>(cStatuses.size()));
      for (size_t s = 0; s < cStatuses.size(); ++s) {
        const std::string stSec =
            "cell_status." + std::to_string(cellStatusIdx++);
        doc.setString(cSec, "status_ref_" + std::to_string(s), stSec);
        statusSerializer_.serialize(doc, stSec, *cStatuses[s]);
      }
    }
  }
}

void GameSaveManager::deserializeGrid(const TomlDocument& doc,
                                      Grid& grid) const {
  for (int y = 0; y < grid.getHeight(); ++y) {
    for (int x = 0; x < grid.getWidth(); ++x) {
      const std::string cSec =
          "cell." + std::to_string(x) + "_" + std::to_string(y);
      const auto walkable = doc.getBool(cSec, "walkable");
      const auto cost = doc.getInt(cSec, "cost");
      const auto vis = doc.getInt(cSec, "vis");
      if (!walkable || !cost || !vis || *cost < 1 || *vis < 0 || *vis > 2) {
        throw std::runtime_error("Invalid cell data at " + cSec);
      }

      Cell& cell = grid.getCell(Position(x, y));
      cell.setWalkable(*walkable);
      cell.setMovementCost(*cost);
      cell.setVisibility(static_cast<CellVisibility>(*vis));

      const int stCount = doc.getInt(cSec, "status_count").value_or(0);
      for (int s = 0; s < stCount; ++s) {
        const auto ref = doc.getString(cSec, "status_ref_" + std::to_string(s));
        if (!ref) {
          throw std::runtime_error("Missing cell status ref in " + cSec);
        }
        cell.addStatus(statusSerializer_.deserialize(doc, *ref));
      }
    }
  }
}

void GameSaveManager::loadInventory(const TomlDocument& doc,
                                    Robot& player) const {
  auto inv = std::make_shared<Inventory>();
  const int itemCount = doc.getInt("player.inventory", "count").value_or(0);
  if (itemCount < 0 || itemCount > 100) {
    throw std::runtime_error("Invalid inventory count");
  }
  for (int i = 0; i < itemCount; ++i) {
    const std::string itSec = "player.inventory." + std::to_string(i);
    const auto t = doc.getInt(itSec, "type");
    const auto v = doc.getInt(itSec, "value");
    if (!t || !v || *t < 0 || *t > 2 || *v <= 0) {
      throw std::runtime_error("Invalid inventory item at " + itSec);
    }
    inv->addItem(Item{static_cast<ItemType>(*t), *v});
  }
  player.setInventory(inv);
}

void GameSaveManager::loadWorldEntities(const TomlDocument& doc,
                                        MapData& mapData) const {
  const int enemyCount = doc.getInt("enemies", "count").value_or(0);
  if (enemyCount < 0 || enemyCount > 500) {
    throw std::runtime_error("Invalid enemies count");
  }
  for (int i = 0; i < enemyCount; ++i) {
    mapData.enemies.push_back(deserializeRobot(
        doc, "enemy." + std::to_string(i), Team::ENEMY, mapData.grid));
  }

  const int factoryCount = doc.getInt("factories", "count").value_or(0);
  if (factoryCount < 0 || factoryCount > 100) {
    throw std::runtime_error("Invalid factories count");
  }
  for (int i = 0; i < factoryCount; ++i) {
    const std::string fSec = "factory." + std::to_string(i);
    const auto fx = doc.getInt(fSec, "x");
    const auto fy = doc.getInt(fSec, "y");
    const auto interval = doc.getInt(fSec, "interval");
    if (!fx || !fy || !interval || *interval <= 0 ||
        !mapData.grid.isValidPosition(Position(*fx, *fy))) {
      throw std::runtime_error("Invalid factory at " + fSec);
    }
    RobotFactory factory(Position(*fx, *fy), *interval);
    if (const auto turnsLeft = doc.getInt(fSec, "turns_until_spawn")) {
      factory.setTurnsUntilSpawn(*turnsLeft);
    }
    mapData.factories.push_back(factory);
  }
}

std::unique_ptr<IGame> GameSaveManager::createGameInstance(
    LevelMode mode, int width, int height,
    const std::string& levelsPath) const {
  switch (mode) {
    case LevelMode::RandomFinite:
      return std::make_unique<Game<RandomFiniteLevelStrategy<3>>>(
          RandomFiniteLevelStrategy<3>(width, height), LevelMode::RandomFinite,
          width, height);
    case LevelMode::Endless:
      return std::make_unique<Game<EndlessLevelStrategy>>(
          EndlessLevelStrategy(width, height), LevelMode::Endless, width,
          height);
    case LevelMode::FixedFile:
      return std::make_unique<Game<FileLevelStrategy>>(
          FileLevelStrategy(levelsPath), LevelMode::FixedFile, width, height);
  }
  return nullptr;
}

SaveOperationResult GameSaveManager::saveGame(const IGame& game,
                                              const std::string& filePath,
                                              bool useCustomTheme) const {
  try {
    TomlDocument doc;
    const World& world = game.getWorld();
    const Grid& grid = world.getGrid();

    doc.setString("meta", "level_mode", levelModeToString(game.getLevelMode()));
    doc.setString("meta", "game_state", gameStateToString(game.getState()));
    doc.setInt("meta", "current_level", game.getCurrentLevel());
    doc.setInt("meta", "turn_number", world.getTurnManager().getTurnNumber());
    doc.setInt("meta", "width", grid.getWidth());
    doc.setInt("meta", "height", grid.getHeight());
    doc.setString("meta", "difficulty",
                  difficultyToString(game.getDifficulty()));
    doc.setBool("meta", "custom_theme", useCustomTheme);

    if (const Robot* lastTarget = world.getLastTarget()) {
      doc.setInt("meta", "last_target_x", lastTarget->getPosition().getX());
      doc.setInt("meta", "last_target_y", lastTarget->getPosition().getY());
    }

    const auto& mods = game.getModifiers();
    doc.setInt("meta", "modifier_count", static_cast<int>(mods.size()));
    for (size_t i = 0; i < mods.size(); ++i) {
      doc.setString("meta", "modifier_" + std::to_string(i), mods[i]->getId());
    }

    serializeGrid(doc, grid);
    serializeRobot(doc, "player", world.getPlayerManager().getPlayer());

    const auto& items = world.getPlayerManager().getInventory().getItems();
    doc.setInt("player.inventory", "count", static_cast<int>(items.size()));
    for (size_t i = 0; i < items.size(); ++i) {
      const std::string itSec = "player.inventory." + std::to_string(i);
      doc.setInt(itSec, "type", static_cast<int>(items[i].type));
      doc.setInt(itSec, "value", items[i].value);
    }

    const auto& enemies = world.getEnemyManager().getEntities();
    doc.setInt("enemies", "count", static_cast<int>(enemies.size()));
    for (size_t i = 0; i < enemies.size(); ++i) {
      serializeRobot(doc, "enemy." + std::to_string(i), enemies[i]);
    }

    const auto& factories = world.getFactoryManager().getEntities();
    doc.setInt("factories", "count", static_cast<int>(factories.size()));
    for (size_t i = 0; i < factories.size(); ++i) {
      const std::string fSec = "factory." + std::to_string(i);
      doc.setInt(fSec, "x", factories[i].getTopLeftPosition().getX());
      doc.setInt(fSec, "y", factories[i].getTopLeftPosition().getY());
      doc.setInt(fSec, "interval", factories[i].getSpawnInterval());
      doc.setInt(fSec, "turns_until_spawn", factories[i].getTurnsUntilSpawn());
    }

    TomlParser parser;
    parser.writeFile(filePath, doc);
    return {true, "Game saved to " + filePath, nullptr};
  } catch (const std::exception& e) {
    return {false, std::string("Save failed: ") + e.what(), nullptr};
  }
}

SaveOperationResult GameSaveManager::loadGame(
    const std::string& filePath) const {
  try {
    TomlParser parser;
    const TomlDocument doc = parser.parseFile(filePath);
    if (!doc.getDuplicateKeys().empty()) {
      throw std::runtime_error("Corrupted save: duplicate key " +
                               doc.getDuplicateKeys().front());
    }

    const auto modeStr = doc.getString("meta", "level_mode");
    const auto stateStr = doc.getString("meta", "game_state");
    const auto curLevel = doc.getInt("meta", "current_level");
    const auto turnNum = doc.getInt("meta", "turn_number");
    const auto width = doc.getInt("meta", "width");
    const auto height = doc.getInt("meta", "height");

    if (!modeStr || !stateStr || !curLevel || !turnNum || !width || !height ||
        *width < 3 || *height < 3 || *width > 200 || *height > 200 ||
        *curLevel < 1 || *turnNum < 1) {
      throw std::runtime_error("Invalid or missing [meta] fields in save file");
    }

    MapData mapData(*width, *height);
    deserializeGrid(doc, mapData.grid);

    Robot player = deserializeRobot(doc, "player", Team::PLAYER, mapData.grid);
    mapData.playerSpawn = player.getPosition();
    loadInventory(doc, player);
    loadWorldEntities(doc, mapData);

    const std::string levelsPath =
        doc.getString("meta", "levels_file_path").value_or("levels.txt");
    auto game = createGameInstance(stringToLevelMode(*modeStr), *width, *height,
                                   levelsPath);

    Difficulty difficulty = Difficulty::Easy;
    if (const auto diffStr = doc.getString("meta", "difficulty")) {
      difficulty = stringToDifficulty(*diffStr);
    }

    std::vector<std::shared_ptr<IModifier>> modifiers;
    const int modCount = doc.getInt("meta", "modifier_count").value_or(0);
    if (modCount < 0 || modCount > 10) {
      throw std::runtime_error("Invalid modifier_count in save file");
    }
    ModifierFactory modifierFactory;
    for (int i = 0; i < modCount; ++i) {
      const auto modId = doc.getString("meta", "modifier_" + std::to_string(i));
      if (!modId) throw std::runtime_error("Missing modifier id in [meta]");
      modifiers.push_back(modifierFactory.createById(*modId));
    }

    game->restoreState(*curLevel, stringToGameState(*stateStr),
                       std::move(mapData), std::move(player), *turnNum,
                       difficulty, std::move(modifiers));

    if (const auto tx = doc.getInt("meta", "last_target_x"),
        ty = doc.getInt("meta", "last_target_y");
        tx && ty && game->getWorld().getGrid().isValidPosition({*tx, *ty})) {
      game->getWorld().setLastTarget({*tx, *ty});
    }

    const bool useCustomTheme =
        doc.getBool("meta", "custom_theme").value_or(false);
    return {true, "Game loaded successfully", std::move(game), useCustomTheme};
  } catch (const std::exception& e) {
    return {false, std::string("Load failed: ") + e.what(), nullptr};
  }
}