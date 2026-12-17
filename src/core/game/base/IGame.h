#ifndef ROBOGM_IGAME_H
#define ROBOGM_IGAME_H

#include <memory>

#include "core/game/base/GameState.h"
#include "core/game/base/LevelMode.h"
#include "core/game/difficulty/IModifier.h"
#include "core/logging/LogCategory.h"
#include "core/map/map_generator/MapGenerator.h"
#include "input/GameCommand.h"

class IGame {
 public:
  virtual ~IGame() = default;

  virtual void startNewGame(std::shared_ptr<IAbility> startingAbility) = 0;
  virtual void restoreState(
      int level, GameState state, MapData&& mapData, Robot&& player,
      int turnNumber, Difficulty difficulty = Difficulty::Easy,
      std::vector<std::shared_ptr<IModifier>> modifiers = {}) = 0;
  virtual bool processCommand(GameCommand cmd) = 0;
  virtual bool castPlayerAbility(size_t abilityIdx, Position targetPos) = 0;

  virtual Difficulty getDifficulty() const = 0;
  virtual bool areUpgradesBlocked() const = 0;
  virtual const std::vector<std::shared_ptr<IModifier>>& getModifiers()
      const = 0;

  virtual GameState getState() const = 0;
  virtual int getCurrentLevel() const = 0;
  virtual LevelMode getLevelMode() const = 0;

  virtual World& getWorld() = 0;
  virtual const World& getWorld() const = 0;
  virtual const Event<LogCategory, const std::string&>& onLogEvent() const = 0;
};

#endif  // ROBOGM_IGAME_H