#include "EnemyController.h"

#include <cstdlib>

#include "engine/World.h"

bool EnemyController::process(std::vector<Robot>& enemies, Robot& player,
                              World& world) {
  for (auto& enemy : enemies) {
    if (!player.isAlive()) break;

    if (enemy.isAlive()) {
      processEnemy(enemy, world, player, enemies);
    }
  }
  return true;
}

void EnemyController::processEnemy(Robot& enemy, World& world, Robot& player,
                                   const std::vector<Robot>& enemies) {
  while (enemy.isAlive()) {
    if (!enemy.getAbilities().empty()) {
      auto& ability = enemy.getAbilities()[0];
      if (enemy.getStats().getEnergy() >= ability->getEnergyCost()) {
        if (const auto aiTarget =
                ability->getTargeting().findAiTarget(world, enemy)) {
          CastContext ctx{world, enemy, *aiTarget};
          ability->use(ctx);
        }
      }
    }

    if (isAdjacent(enemy.getPosition(), player.getPosition())) {
      if (enemy.getStats().getEnergy() >= ATTACK_ENERGY_COST) {
        tryAttackPlayer(enemy, player);
        world.emitLog(LogCategory::GameInfo, "Enemy attacked player");
      }
      break;
    }

    if (!enemy.canMove()) break;

    if (!tryMoveTowards(enemy, world, player.getPosition(), player, enemies)) {
      break;
    }
  }

  enemy.onTurnEnd();
  if (!enemy.isAlive()) {
    player.gainExp(Robot::EXP_PER_KILL);
  }
}

void EnemyController::tryAttackPlayer(Robot& enemy, Robot& player) {
  if (enemy.getStats().consumeEnergy(ATTACK_ENERGY_COST)) {
    enemy.interactWith(player);
  }
}

bool EnemyController::tryMoveTowards(Robot& enemy, World& world,
                                     Position targetPos, const Robot& player,
                                     const std::vector<Robot>& enemies) {
  const Position currPos = enemy.getPosition();

  const int dx = targetPos.getX() > currPos.getX()   ? 1
                 : targetPos.getX() < currPos.getX() ? -1
                                                     : 0;
  const int dy = targetPos.getY() > currPos.getY()   ? 1
                 : targetPos.getY() < currPos.getY() ? -1
                                                     : 0;

  const bool preferX = std::abs(targetPos.getX() - currPos.getX()) >=
                       std::abs(targetPos.getY() - currPos.getY());

  const Position stepX = currPos.translated(dx, 0);
  const Position stepY = currPos.translated(0, dy);

  if (preferX) {
    if (dx != 0 && tryStepTo(enemy, stepX, world, player, enemies)) return true;
    if (dy != 0 && tryStepTo(enemy, stepY, world, player, enemies)) return true;
  } else {
    if (dy != 0 && tryStepTo(enemy, stepY, world, player, enemies)) return true;
    if (dx != 0 && tryStepTo(enemy, stepX, world, player, enemies)) return true;
  }

  return false;
}

bool EnemyController::tryStepTo(Robot& enemy, Position pos, World& world,
                                const Robot& player,
                                const std::vector<Robot>& enemies) {
  auto& grid = world.getGrid();
  if (!grid.isValidPosition(pos) || !grid.getCell(pos).isWalkable() ||
      isOccupied(pos, player, enemies)) {
    return false;
  }

  const int cellCost = grid.getCell(pos).getMovementCost();
  const int energyCost = MOVE_ENERGY_MULTIPLIER * cellCost;

  if (enemy.getStats().getCurrentMP() < cellCost ||
      enemy.getStats().getEnergy() < energyCost) {
    return false;
  }

  enemy.getStats().consumeMP(cellCost);
  enemy.getStats().consumeEnergy(energyCost);
  enemy.setPosition(pos);
  world.emitLog(LogCategory::GameInfo, "Enemy moved to (" +
                                           std::to_string(pos.getX()) + ", " +
                                           std::to_string(pos.getY()) + ")");

  if (auto status = grid.getCell(pos).takeRandomStatus()) {
    enemy.addStatus(status);
  }

  return true;
}

bool EnemyController::isOccupied(Position pos, const Robot& player,
                                 const std::vector<Robot>& enemies) const {
  if (player.getPosition() == pos) return true;

  for (const auto& enemy : enemies) {
    if (enemy.isAlive() && enemy.getPosition() == pos) {
      return true;
    }
  }
  return false;
}

bool EnemyController::isAdjacent(Position a, Position b) const {
  return a.distanceTo(b) == 1;
}