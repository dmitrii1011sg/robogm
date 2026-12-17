#ifndef ROBOGM_WORLD_H
#define ROBOGM_WORLD_H

#include <optional>
#include <vector>

#include "core/logging/LogCategory.h"
#include "core/map/grid/Grid.h"
#include "core/map/map_generator/MapGenerator.h"
#include "engine/managers/enemy_manager/EnemyManager.h"
#include "engine/managers/factory_manager/FactoryManager.h"
#include "engine/managers/player_manager/PlayerManager.h"
#include "engine/managers/turn_manager/TurnManager.h"
#include "engine/visibility_service/VisibilityService.h"

class World {
 private:
  Grid grid_;
  PlayerManager playerManager_;
  EnemyManager enemyManager_;
  FactoryManager factoryManager_;
  TurnManager turnManager_;
  VisibilityService visibilityService_;
  std::optional<Position> lastTargetPos_;
  Difficulty difficulty_ = Difficulty::Easy;
  int currentLevel_ = 1;

  Event<LogCategory, const std::string&> onLogEvent_;
  ScopedConnection playerRankConn_;

 public:
  World(int width, int height);

  void loadLevel(MapData&& mapData, Robot&& player, bool resetTurn = false);
  Robot takePlayer();

  PlayerManager& getPlayerManager() { return playerManager_; }
  const PlayerManager& getPlayerManager() const { return playerManager_; }

  EnemyManager& getEnemyManager() { return enemyManager_; }
  const EnemyManager& getEnemyManager() const { return enemyManager_; }

  FactoryManager& getFactoryManager() { return factoryManager_; }
  const FactoryManager& getFactoryManager() const { return factoryManager_; }

  TurnManager& getTurnManager() { return turnManager_; }
  const TurnManager& getTurnManager() const { return turnManager_; }

  const Grid& getGrid() const { return grid_; }
  Grid& getGrid() { return grid_; }

  Robot* getRobotAt(Position pos);
  const Robot* getRobotAt(Position pos) const;

  void setDifficulty(Difficulty diff) { difficulty_ = diff; }
  Difficulty getDifficulty() const { return difficulty_; }

  void setCurrentLevel(int lvl) { currentLevel_ = lvl; }
  int getCurrentLevel() const { return currentLevel_; }

  const Robot* getLastTarget() const;
  void setLastTarget(Position pos);
  void clearLastTarget() { lastTargetPos_ = std::nullopt; }

  bool processCommand(GameCommand cmd);
  void endTurn();
  void cleanDeadEntities();
  void updateVisibility();

  const Event<LogCategory, const std::string&>& onLogEvent() const {
    return onLogEvent_;
  }
  void emitLog(LogCategory category, const std::string& message) const {
    onLogEvent_.notify(category, message);
  }
};

#endif  // ROBOGM_WORLD_H