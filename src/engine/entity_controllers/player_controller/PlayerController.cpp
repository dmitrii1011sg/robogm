#include "PlayerController.h"

#include "engine/World.h"

bool PlayerController::processCommand(GameCommand cmd, Robot& player,
                                      World& world) {
  if (!player.isAlive()) return false;

  switch (cmd) {
    case GameCommand::MoveUp:
      return tryMoveOrAttack(0, -1, player, world);
    case GameCommand::MoveDown:
      return tryMoveOrAttack(0, 1, player, world);
    case GameCommand::MoveLeft:
      return tryMoveOrAttack(-1, 0, player, world);
    case GameCommand::MoveRight:
      return tryMoveOrAttack(1, 0, player, world);
    default:
      return false;
  }
}

bool PlayerController::tryMoveOrAttack(int dx, int dy, Robot& player,
                                       World& world) {
  const Position targetPos = player.getPosition().translated(dx, dy);

  if (!world.getGrid().isValidPosition(targetPos)) {
    world.emitLog(LogCategory::GameError,
                  "Player attempted to move out of map bounds to (" +
                      std::to_string(targetPos.getX()) + ", " +
                      std::to_string(targetPos.getY()) + ")");
    return false;
  }

  Robot* targetEnemy = world.getEnemyManager().getEnemyAt(targetPos);

  if (targetEnemy != nullptr) {
    if (player.getStats().consumeEnergy(BASE_ATTACK_ENERGY)) {
      player.interactWith(*targetEnemy);
      world.emitLog(LogCategory::GameInfo,
                    "Player attacked enemy at (" +
                        std::to_string(targetPos.getX()) + ", " +
                        std::to_string(targetPos.getY()) + ")");
      if (targetEnemy->isAlive()) {
        world.setLastTarget(targetPos);
      } else {
        world.clearLastTarget();
      }
      world.cleanDeadEntities();
      return true;
    }

    world.emitLog(LogCategory::GameError,
                  "Player has not enough energy to attack");
    return false;
  }

  if (!world.getGrid().getCell(targetPos).isWalkable()) {
    world.emitLog(LogCategory::GameError,
                  "Player attempted to step on impassable cell (" +
                      std::to_string(targetPos.getX()) + ", " +
                      std::to_string(targetPos.getY()) + ")");
    return false;
  }

  if (!player.canMove()) {
    world.emitLog(LogCategory::GameError,
                  "Player cannot move (immobilized by status)");
    return false;
  }

  const int cellCost = world.getGrid().getCell(targetPos).getMovementCost();
  const int energyCost = MOVE_ENERGY_MULTIPLIER * cellCost;

  if (player.getStats().getCurrentMP() >= cellCost &&
      player.getStats().getEnergy() >= energyCost) {
    player.getStats().consumeMP(cellCost);
    player.getStats().consumeEnergy(energyCost);
    player.setPosition(targetPos);
    world.emitLog(LogCategory::GameInfo,
                  "Player moved to (" + std::to_string(targetPos.getX()) +
                      ", " + std::to_string(targetPos.getY()) + ")");

    if (auto status = world.getGrid().getCell(targetPos).takeRandomStatus()) {
      player.addStatus(status);
    }
    return true;
  }

  world.emitLog(LogCategory::GameError,
                "Player has not enough MP or Energy to move");
  return false;
}

bool PlayerController::castAbility(Robot& player, std::size_t abilityIdx,
                                   World& world, Position targetPos) {
  if (!player.isAlive()) return false;

  const auto& abilities = player.getAbilities();
  if (abilityIdx >= abilities.size()) return false;

  CastContext ctx{world, player, targetPos};
  if (abilities[abilityIdx]->use(ctx)) {
    world.cleanDeadEntities();
    world.updateVisibility();
    return true;
  }
  return false;
}