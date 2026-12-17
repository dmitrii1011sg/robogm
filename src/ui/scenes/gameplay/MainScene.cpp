#include "MainScene.h"

#include <stdexcept>
#include <string>

#include "core/config/AppPaths.h"
#include "ui/components/map/MapView.h"
#include "ui/components/map/visual_policy/FileVisualPolicy.h"
#include "ui/components/panel/Panel.h"
#include "ui/scenes/gameplay/GameoverScene.h"
#include "ui/scenes/gameplay/HelpScene.h"
#include "ui/scenes/gameplay/InventoryScene.h"
#include "ui/scenes/gameplay/PauseMenuScene.h"
#include "ui/scenes/menus/AbilityMenuScene.h"
#include "ui/scenes/menus/RankUpScene.h"

MainScene::MainScene(IRenderer& renderer, std::unique_ptr<IGame> game,
                     bool useCustomTheme)
    : renderer_(renderer),
      game_(std::move(game)),
      useCustomTheme_(useCustomTheme) {
  if (!game_) {
    throw std::invalid_argument("MainScene requires a valid IGame instance");
  }
}

void MainScene::init() {
  auto mainCol = std::make_shared<Container>(LayoutDirection::Vertical);
  auto sideCol = std::make_shared<Container>(LayoutDirection::Vertical);

  if (useCustomTheme_) {
    mapView_ = std::make_shared<MapView<FileVisualPolicy>>(
        game_->getWorld(), FileVisualPolicy(std::string(AppPaths::THEME_FILE)));
  } else {
    mapView_ =
        std::make_shared<MapView<StandardVisualPolicy>>(game_->getWorld());
  }

  mainCol->addChild(std::make_shared<Panel>(mapView_, " MAP "), 0);

  turnLabel_ = std::make_shared<Label>("Turn: 1");
  hpBar_ = std::make_shared<ProgressBar>("HP", 100, 100, Color::Green());
  energyBar_ = std::make_shared<ProgressBar>("EN", 50, 50, Color::Yellow());
  mpBar_ = std::make_shared<ProgressBar>("MP", 4, 4, Color::Cyan());
  expBar_ = std::make_shared<ProgressBar>("XP", 0, 100, Color::Magenta());
  playerStatusLabel_ = std::make_shared<Label>("Effects: None");

  auto statsContainer = std::make_shared<Container>(LayoutDirection::Vertical);
  statsContainer->addChild(turnLabel_, 1);
  statsContainer->addChild(hpBar_, 1);
  statsContainer->addChild(energyBar_, 1);
  statsContainer->addChild(mpBar_, 1);
  statsContainer->addChild(expBar_, 1);
  statsContainer->addChild(playerStatusLabel_, 1);

  mainCol->addChild(std::make_shared<Panel>(statsContainer, " STATS "), 8);

  wrapLabel_ = std::make_shared<Label>("");
  sideCol->addChild(std::make_shared<Panel>(wrapLabel_, " Controls "), 0);

  targetHpBar_ = std::make_shared<ProgressBar>("HP", 0, 100, Color::Red());
  targetInfoLabel_ = std::make_shared<Label>("No Target");

  auto targetContainer = std::make_shared<Container>(LayoutDirection::Vertical);
  targetContainer->addChild(targetHpBar_, 1);
  targetContainer->addChild(targetInfoLabel_, 4);

  sideCol->addChild(std::make_shared<Panel>(targetContainer, " TARGET "), 7);

  rootLayout_ = std::make_shared<Container>(LayoutDirection::Horizontal);
  rootLayout_->addChild(mainCol, 0);
  rootLayout_->addChild(sideCol, 24);

  updateUiState();
}

void MainScene::onResume() { updateUiState(); }

void MainScene::update(GameCommand cmd, SceneManager& manager) {
  if (!gameLogConn_) {
    gameLogConn_ = game_->onLogEvent().subscribe(
        [&manager](LogCategory cat, const std::string& msg) {
          manager.emitLog(cat, msg);
        });
  }

  if (cmd == GameCommand::Quit) {
    manager.pushScene(
        std::make_unique<PauseMenuScene>(renderer_, *game_, useCustomTheme_));
    return;
  }

  handleCommand(cmd, manager);
  updateUiState();
  checkGameOver(manager);

  Robot& player = game_->getWorld().getPlayerManager().getPlayer();
  if (player.isAlive() && player.getPendingRankUps() > 0) {
    manager.pushScene(
        std::make_unique<RankUpScene>(player, game_->areUpgradesBlocked()));
  }
}

void MainScene::handleCommand(GameCommand cmd, SceneManager& manager) {
  if (targetingMode_) {
    handleTargetingCommand(cmd);
    return;
  }

  if (handleMapLens(cmd)) {
    return;
  }

  World& world = game_->getWorld();
  Robot& player = world.getPlayerManager().getPlayer();

  if (cmd == GameCommand::OpenAbilities) {
    manager.pushScene(std::make_unique<AbilityMenuScene>(
        player, [this](std::size_t idx) { activateOrTargetAbility(idx); }));
    return;
  }

  if (cmd == GameCommand::OpenInventory) {
    manager.pushScene(std::make_unique<InventoryScene>(
        world.getPlayerManager().getInventory(), player));
    return;
  }

  if (cmd == GameCommand::OpenHelp) {
    manager.pushScene(std::make_unique<HelpScene>());
    return;
  }

  game_->processCommand(cmd);
}

void MainScene::activateOrTargetAbility(std::size_t abilityIdx) {
  World& world = game_->getWorld();
  Robot& player = world.getPlayerManager().getPlayer();
  const auto& abilities = player.getAbilities();
  if (abilityIdx >= abilities.size()) return;

  const auto& ability = abilities[abilityIdx];
  const auto& targeting = ability->getTargeting();
  if (!targeting.requiresCursor()) {
    if (game_->castPlayerAbility(abilityIdx, player.getPosition())) {
      updateUiState();
    }
  } else {
    targetingMode_ = true;
    activeAbilityIndex_ = abilityIdx;
    targetCursor_ = player.getPosition();
    mapView_->setTargeting(true, targetCursor_, targeting.getRange());
    updateUiState();
  }
}

void MainScene::handleTargetingCommand(GameCommand cmd) {
  World& world = game_->getWorld();
  Robot& player = world.getPlayerManager().getPlayer();
  const auto& abilities = player.getAbilities();
  if (activeAbilityIndex_ >= abilities.size()) {
    targetingMode_ = false;
    mapView_->setTargeting(false);
    return;
  }

  const int range = abilities[activeAbilityIndex_]->getTargeting().getRange();
  Position nextCursor = targetCursor_;

  switch (cmd) {
    case GameCommand::MoveUp:
      nextCursor = targetCursor_.translated(0, -1);
      break;
    case GameCommand::MoveDown:
      nextCursor = targetCursor_.translated(0, 1);
      break;
    case GameCommand::MoveLeft:
      nextCursor = targetCursor_.translated(-1, 0);
      break;
    case GameCommand::MoveRight:
      nextCursor = targetCursor_.translated(1, 0);
      break;
    case GameCommand::Select:
      if (game_->castPlayerAbility(activeAbilityIndex_, targetCursor_)) {
        targetingMode_ = false;
        mapView_->setTargeting(false);
        updateUiState();
      }
      return;
    case GameCommand::Back:
      targetingMode_ = false;
      mapView_->setTargeting(false);
      return;
    default:
      break;
  }

  if (world.getGrid().isValidPosition(nextCursor) &&
      player.getPosition().distanceTo(nextCursor) <= range) {
    targetCursor_ = nextCursor;
    mapView_->setTargeting(true, targetCursor_, range);
  }
}

bool MainScene::handleMapLens(GameCommand cmd) {
  auto toggleLens = [this](ViewMode targetMode) {
    if (mapView_->getViewMode() == targetMode) {
      mapView_->setViewMode(ViewMode::Standard);
    } else {
      mapView_->setViewMode(targetMode);
    }
  };

  switch (cmd) {
    case GameCommand::ToggleStandard:
      mapView_->setViewMode(ViewMode::Standard);
      return true;
    case GameCommand::ToggleHighlightMovementCost:
      toggleLens(ViewMode::HighlightMovementCost);
      return true;
    case GameCommand::ToggleHighlightEnemies:
      toggleLens(ViewMode::HighlightEnemies);
      return true;
    case GameCommand::ToggleHighlightImpassable:
      toggleLens(ViewMode::HighlightImpassable);
      return true;
    case GameCommand::ToggleHighlightStatuses:
      toggleLens(ViewMode::HighlightStatuses);
      return true;
    default:
      return false;
  }
}

void MainScene::updateUiState() {
  updatePlayerStatsUi();
  updateControlsHintUi();
  updateTargetPanelUi();
}

void MainScene::updatePlayerStatsUi() {
  const World& world = game_->getWorld();
  const Robot& player = world.getPlayerManager().getPlayer();
  const Stats& stats = player.getStats();

  turnLabel_->setText(
      "Lvl: " + std::to_string(game_->getCurrentLevel()) +
      " | Turn: " + std::to_string(world.getTurnManager().getTurnNumber()) +
      " | Rank: " + std::to_string(stats.getRank()) +
      " | ATK: " + std::to_string(stats.getAttack()) + " | Items: " +
      std::to_string(
          world.getPlayerManager().getInventory().getItems().size()));
  hpBar_->setValue(stats.getHp(), stats.getMaxHp());
  energyBar_->setValue(stats.getEnergy(), stats.getMaxEnergy());
  mpBar_->setValue(stats.getCurrentMP(), stats.getSpeed());
  expBar_->setValue(stats.getExp(), stats.getExpToNextRank());

  const auto& pStatuses = player.getStatuses();
  if (pStatuses.empty()) {
    playerStatusLabel_->setText("Effects: None");
    return;
  }

  std::string eff = "Effects: ";
  for (std::size_t i = 0; i < pStatuses.size(); ++i) {
    if (i > 0) eff += ", ";
    eff += pStatuses[i]->getName();
  }
  playerStatusLabel_->setText(eff);
}

void MainScene::updateControlsHintUi() {
  if (targetingMode_) {
    wrapLabel_->setText(
        "TARGETING MODE\nWASD - Move []\nENTER - Cast\nESC - Cancel");
    return;
  }

  const std::string diffStr =
      (game_->getDifficulty() == Difficulty::Hard)     ? "Hard"
      : (game_->getDifficulty() == Difficulty::Normal) ? "Normal"
                                                       : "Easy";
  std::string modStr;
  for (const auto& mod : game_->getModifiers()) {
    modStr += "\n* " + mod->getId();
  }
  wrapLabel_->setText("E - Abilities\nI - Inventory\nH - Help\n0-4 - Lens [" +
                      mapView_->getViewModeName() +
                      "]\nENTER - End Turn\nQ - Menu\n\nDiff: " + diffStr +
                      modStr);
}

void MainScene::updateTargetPanelUi() {
  const World& world = game_->getWorld();
  const Robot* target =
      targetingMode_ ? world.getRobotAt(targetCursor_) : world.getLastTarget();

  if (target == nullptr || !target->isAlive() ||
      target->getTeam() == Team::PLAYER) {
    targetHpBar_->setValue(0, 100);
    targetInfoLabel_->setText("No Target");
    return;
  }

  const Stats& tStats = target->getStats();
  targetHpBar_->setValue(tStats.getHp(), tStats.getMaxHp());

  std::string info = "ATK: " + std::to_string(tStats.getAttack()) +
                     " | Rank: " + std::to_string(tStats.getRank());
  if (!target->getAbilities().empty()) {
    info += "\nSkill: " + target->getAbilities()[0]->getName();
  }

  const auto& tStatuses = target->getStatuses();
  if (!tStatuses.empty()) {
    info += "\nEff: ";
    for (std::size_t i = 0; i < tStatuses.size(); ++i) {
      if (i > 0) info += ", ";
      info += tStatuses[i]->getName();
    }
  }
  targetInfoLabel_->setText(info);
}

void MainScene::checkGameOver(SceneManager& manager) {
  if (game_->getState() == GameState::Defeat) {
    manager.pushScene(std::make_unique<GameoverScene>(renderer_, "You died."));
    return;
  }

  if (game_->getState() == GameState::Victory) {
    manager.pushScene(std::make_unique<GameoverScene>(
        renderer_, "Victory! All levels cleared!"));
    return;
  }
}

void MainScene::draw(IRenderer& renderer) const {
  if (rootLayout_) {
    rootLayout_->draw(renderer, 0, 0, renderer.getWidth(),
                      renderer.getHeight());
  }
}