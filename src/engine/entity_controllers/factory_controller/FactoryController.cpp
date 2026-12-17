#include "FactoryController.h"

#include <algorithm>
#include <memory>

#include "core/abilities/heal/HealAbility.h"
#include "core/abilities/teleport/TeleportAbility.h"
#include "core/entities/robot/Robot.h"
#include "engine/World.h"

void FactoryController::process(std::vector<RobotFactory>& factories,
                                World& world) {
  const auto& grid = world.getGrid();
  const auto& player = world.getPlayerManager().getPlayer();
  std::uniform_int_distribution<int> abilityDist(0, 1);

  const int extraRank = (world.getDifficulty() == Difficulty::Normal) ? 1
                        : (world.getDifficulty() == Difficulty::Hard) ? 2
                                                                      : 0;
  const int targetRank = std::max(1, world.getCurrentLevel() + extraRank);

  for (RobotFactory& factory : factories) {
    if (!factory.tick()) continue;

    for (const Position& pos : factory.getAdjacentPositions()) {
      if (!grid.isValidPosition(pos) || !grid.getCell(pos).isWalkable()) {
        continue;
      }
      if (player.getPosition() == pos ||
          world.getEnemyManager().getEnemyAt(pos) != nullptr) {
        continue;
      }

      Robot enemy(pos, Stats(SPAWN_HP, SPAWN_ATTACK, SPAWN_ENERGY),
                  Team::ENEMY);
      enemy.promoteToRank(targetRank);
      if (abilityDist(rng_) == 0) {
        enemy.addAbility(std::make_shared<HealAbility>());
      } else {
        enemy.addAbility(std::make_shared<TeleportAbility>());
      }

      world.getEnemyManager().addEntity(std::move(enemy));
      break;
    }
  }
}