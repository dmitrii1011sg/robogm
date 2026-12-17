#include "EnemyManager.h"

#include "engine/World.h"

void EnemyManager::updateTurn(World& world) {
  controller_.process(entities_, world.getPlayerManager().getPlayer(), world);
}

void EnemyManager::cleanUp() {
  std::erase_if(entities_, [](const Robot& enemy) { return !enemy.isAlive(); });
}

Robot* EnemyManager::getEnemyAt(Position pos) {
  for (auto& enemy : entities_) {
    if (enemy.isAlive() && enemy.getPosition() == pos) {
      return &enemy;
    }
  }
  return nullptr;
}

const Robot* EnemyManager::getEnemyAt(Position pos) const {
  for (const auto& enemy : entities_) {
    if (enemy.isAlive() && enemy.getPosition() == pos) {
      return &enemy;
    }
  }
  return nullptr;
}