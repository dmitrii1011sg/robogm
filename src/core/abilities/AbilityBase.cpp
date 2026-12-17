#include "AbilityBase.h"

#include <stdexcept>

#include "core/entities/robot/Robot.h"
#include "core/logging/LogCategory.h"
#include "engine/World.h"

AbilityBase::AbilityBase(int energyCost, int level)
    : level_(level), energyCost_(energyCost) {
  if (energyCost < 0 || level < 1) {
    throw std::invalid_argument("Invalid AbilityBase parameters");
  }
}

bool AbilityBase::use(CastContext& ctx) {
  if (!ctx.caster.isAlive()) return false;

  if (!getTargeting().isValidTarget(ctx.world, ctx.caster, ctx.targetPos)) {
    if (ctx.caster.getTeam() == Team::PLAYER) {
      ctx.world.emitLog(LogCategory::GameError,
                        "Invalid target for ability: " + getName());
    }
    return false;
  }

  if (ctx.caster.getStats().getEnergy() < energyCost_) {
    if (ctx.caster.getTeam() == Team::PLAYER) {
      ctx.world.emitLog(LogCategory::GameError,
                        "Not enough energy for ability: " + getName());
    }
    return false;
  }

  ctx.caster.getStats().consumeEnergy(energyCost_);
  const std::string actor =
      (ctx.caster.getTeam() == Team::PLAYER) ? "Player" : "Enemy";

  if (!ctx.caster.tryCastAbilityTrigger()) {
    ctx.world.emitLog(
        LogCategory::GameInfo,
        actor + " ability canceled by status/modifier: " + getName());
    return true;
  }

  ctx.world.emitLog(LogCategory::GameInfo,
                    actor + " used " + getName() + " at (" +
                        std::to_string(ctx.targetPos.getX()) + ", " +
                        std::to_string(ctx.targetPos.getY()) + ")");
  applyEffect(ctx);
  return true;
}