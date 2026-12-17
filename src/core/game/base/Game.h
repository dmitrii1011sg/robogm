#ifndef ROBOGM_GAME_H
#define ROBOGM_GAME_H

#include <cstddef>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "core/abilities/area_strike/AreaStrikeAbility.h"
#include "core/game/base/GameState.h"
#include "core/game/base/IGame.h"
#include "core/game/base/LevelMode.h"
#include "core/game/difficulty/Difficulty.h"
#include "core/game/difficulty/IModifier.h"
#include "core/game/difficulty/ModifierFactory.h"
#include "core/game/level_strategies/ILevelStrategy.h"
#include "engine/World.h"

template <typename LevelStrategy>
class Game : public IGame {
  static_assert(std::is_base_of_v<ILevelStrategy, LevelStrategy>,
                "LevelStrategy must inherit from ILevelStrategy");

 public:
  Game(LevelStrategy strategy, LevelMode mode, int initialWidth,
       int initialHeight, Difficulty difficulty = Difficulty::Easy)
      : difficulty_(difficulty),
        levelStrategy_(std::move(strategy)),
        levelMode_(mode),
        world_(initialWidth, initialHeight) {
    world_.setDifficulty(difficulty_);
    worldLogConn_ = world_.onLogEvent().subscribe(
        [this](LogCategory cat, const std::string& msg) {
          onLogEvent_.notify(cat, msg);
        });
  }

  void startNewGame(std::shared_ptr<IAbility> startingAbility) override {
    currentLevel_ = 1;
    world_.setCurrentLevel(currentLevel_);
    onLogEvent_.notify(LogCategory::AppInfo, "Started new game (Level 1)");
    state_ = GameState::InProgress;

    MapData firstMap = levelStrategy_.createLevel(currentLevel_, difficulty_);
    Robot player(firstMap.playerSpawn, Stats(100, 10, 50, 3), Team::PLAYER);

    if (!startingAbility) {
      startingAbility = std::make_shared<AreaStrikeAbility>();
    }
    player.addAbility(std::move(startingAbility));

    ModifierFactory modifierFactory;
    modifiers_ = modifierFactory.createRandomModifiers(difficulty_);
    applyModifiers(player);

    world_.loadLevel(std::move(firstMap), std::move(player), true);
  }

  void restoreState(
      int level, GameState state, MapData&& mapData, Robot&& player,
      int turnNumber, Difficulty difficulty,
      std::vector<std::shared_ptr<IModifier>> modifiers) override {
    currentLevel_ = level;
    state_ = state;
    difficulty_ = difficulty;
    modifiers_ = std::move(modifiers);
    applyModifiers(player);

    world_.setDifficulty(difficulty_);
    world_.setCurrentLevel(currentLevel_);
    world_.loadLevel(std::move(mapData), std::move(player), true);
    for (int t = 1; t < turnNumber; ++t) {
      world_.getTurnManager().nextTurn();
    }
  }

  bool processCommand(GameCommand cmd) override {
    if (state_ != GameState::InProgress) {
      return false;
    }

    const bool actionTaken = world_.processCommand(cmd);
    if (actionTaken) {
      checkLevelCompletion();
    }
    return actionTaken;
  }

  bool castPlayerAbility(std::size_t abilityIdx, Position targetPos) override {
    if (state_ != GameState::InProgress) {
      return false;
    }

    const bool casted =
        world_.getPlayerManager().castAbility(abilityIdx, world_, targetPos);
    if (casted) {
      checkLevelCompletion();
    }
    return casted;
  }

  Difficulty getDifficulty() const override { return difficulty_; }
  bool areUpgradesBlocked() const override { return blockUpgrades_; }
  const std::vector<std::shared_ptr<IModifier>>& getModifiers() const override {
    return modifiers_;
  }

  GameState getState() const override { return state_; }
  int getCurrentLevel() const override { return currentLevel_; }
  LevelMode getLevelMode() const override { return levelMode_; }

  World& getWorld() override { return world_; }
  const World& getWorld() const override { return world_; }

  const Event<LogCategory, const std::string&>& onLogEvent() const override {
    return onLogEvent_;
  }

 private:
  Difficulty difficulty_;
  std::vector<std::shared_ptr<IModifier>> modifiers_;
  bool keepStatuses_ = false;
  bool blockUpgrades_ = false;
  LevelStrategy levelStrategy_;
  LevelMode levelMode_;
  World world_;
  int currentLevel_ = 1;
  GameState state_ = GameState::InProgress;

  Event<LogCategory, const std::string&> onLogEvent_;
  ScopedConnection worldLogConn_;

  void applyModifiers(Robot& player) {
    keepStatuses_ = false;
    blockUpgrades_ = false;
    for (auto& mod : modifiers_) {
      mod->apply(player);
      if (mod->keepsStatusesBetweenLevels()) keepStatuses_ = true;
      if (mod->blocksAbilityUpgrades()) blockUpgrades_ = true;
    }
  }

  void checkLevelCompletion() {
    if (!world_.getPlayerManager().getPlayer().isAlive()) {
      state_ = GameState::Defeat;
      onLogEvent_.notify(LogCategory::GameInfo, "Game over: Defeat");
      return;
    }
    if (world_.getEnemyManager().getEntities().empty()) {
      if (levelStrategy_.hasNextLevel(currentLevel_)) {
        advanceToNextLevel();
      } else {
        state_ = GameState::Victory;
        onLogEvent_.notify(LogCategory::GameInfo, "Game over: Victory");
      }
    }
  }

  void advanceToNextLevel() {
    ++currentLevel_;
    world_.setCurrentLevel(currentLevel_);
    Robot player = world_.takePlayer();
    player.prepareForNextLevel(keepStatuses_);
    onLogEvent_.notify(LogCategory::GameInfo,
                       "Advanced to level " + std::to_string(currentLevel_));

    MapData nextMap = levelStrategy_.createLevel(currentLevel_, difficulty_);
    world_.loadLevel(std::move(nextMap), std::move(player), false);
  }
};

#endif  // ROBOGM_GAME_H