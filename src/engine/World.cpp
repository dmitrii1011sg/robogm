#include "World.h"

#include <utility>

World::World(int width, int height)
    : grid_(width, height),
      playerManager_(
          Robot(Position(1, 1), Stats(100, 10, 50, 3), Team::PLAYER)) {}

void World::loadLevel(MapData&& mapData, Robot&& player, bool resetTurn) {
  grid_ = std::move(mapData.grid);
  player.setPosition(mapData.playerSpawn);
  playerManager_ = PlayerManager(std::move(player));
  playerRankConn_ =
      playerManager_.getPlayer().onRankUpEvent().subscribe([this](int newRank) {
        emitLog(LogCategory::GameInfo,
                "Player reached Rank " + std::to_string(newRank));
      });
  enemyManager_ = EnemyManager(std::move(mapData.enemies));
  factoryManager_ = FactoryManager(std::move(mapData.factories));
  clearLastTarget();

  if (resetTurn) {
    turnManager_ = TurnManager();
  }

  updateVisibility();
}

Robot World::takePlayer() { return std::move(playerManager_.getPlayer()); }

Robot* World::getRobotAt(Position pos) {
  if (playerManager_.getPlayer().getPosition() == pos) {
    return &playerManager_.getPlayer();
  }

  return enemyManager_.getEnemyAt(pos);
}

const Robot* World::getRobotAt(Position pos) const {
  if (playerManager_.getPlayer().getPosition() == pos) {
    return &playerManager_.getPlayer();
  }

  return enemyManager_.getEnemyAt(pos);
}

const Robot* World::getLastTarget() const {
  if (!lastTargetPos_.has_value()) return nullptr;

  const Robot* target = getRobotAt(lastTargetPos_.value());
  if (target != nullptr && target->isAlive() &&
      target->getTeam() != Team::PLAYER) {
    return target;
  }
  return nullptr;
}

void World::setLastTarget(Position pos) { lastTargetPos_ = pos; }

bool World::processCommand(GameCommand cmd) {
  if (cmd == GameCommand::Select) {
    endTurn();
    return true;
  }

  const bool actionTaken = playerManager_.handleCommand(cmd, *this);
  if (actionTaken) {
    updateVisibility();
  }

  return actionTaken;
}

void World::endTurn() {
  playerManager_.updateTurn(*this);
  enemyManager_.updateTurn(*this);
  factoryManager_.updateTurn(*this);

  playerManager_.cleanUp();
  enemyManager_.cleanUp();
  factoryManager_.cleanUp();

  if (getLastTarget() == nullptr) {
    clearLastTarget();
  }

  turnManager_.nextTurn();
  updateVisibility();
}

void World::cleanDeadEntities() {
  enemyManager_.cleanUp();
  if (getLastTarget() == nullptr) {
    clearLastTarget();
  }
}

void World::updateVisibility() {
  visibilityService_.updateVisibility(
      grid_, playerManager_.getPlayer().getPosition(),
      playerManager_.getPlayer().getStats().getSightRange());
}