#include "TeleportAbility.h"

#include <algorithm>

#include "core/entities/robot/Robot.h"
#include "engine/World.h"

TeleportAbility::TeleportAbility()
    : AbilityBase(BASE_ENERGY_COST), targeting_(BASE_RANGE) {}

std::string TeleportAbility::getId() const { return "teleport"; }

std::string TeleportAbility::getName() const {
  return "Teleport (Lv." + std::to_string(level_) + ")";
}

std::string TeleportAbility::getDescription() const {
  return "Blink up to " + std::to_string(range_) + " cells (" +
         std::to_string(energyCost_) + " EN) [Up: -" +
         std::to_string(ENERGY_COST_STEP) + " EN]";
}

const ITargetingStrategy& TeleportAbility::getTargeting() const {
  return targeting_;
}

void TeleportAbility::upgrade() {
  ++level_;
  energyCost_ = std::max(MIN_ENERGY_COST, energyCost_ - ENERGY_COST_STEP);
}

void TeleportAbility::applyEffect(CastContext& ctx) {
  ctx.caster.setPosition(ctx.targetPos);
  Grid& grid = ctx.world.getGrid();
  auto cellStatus = grid.getCell(ctx.targetPos).takeRandomStatus();
  if (cellStatus) {
    ctx.caster.addStatus(cellStatus);
  }
}