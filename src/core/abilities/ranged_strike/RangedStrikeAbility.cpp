#include "RangedStrikeAbility.h"

#include <memory>

#include "core/entities/robot/Robot.h"
#include "core/statuses/burn_status/BurnStatus.h"
#include "engine/World.h"

RangedStrikeAbility::RangedStrikeAbility()
    : AbilityBase(BASE_ENERGY_COST), targeting_(BASE_RANGE) {}

std::string RangedStrikeAbility::getId() const { return "ranged_strike"; }

std::string RangedStrikeAbility::getName() const {
  return "Ranged Strike (Lv." + std::to_string(level_) + ")";
}

std::string RangedStrikeAbility::getDescription() const {
  return "DMG " + std::to_string(damage_) + " (rng " + std::to_string(range_) +
         ") + Burn [Up: +" + std::to_string(DAMAGE_UPGRADE_STEP) + " DMG]";
}

const ITargetingStrategy& RangedStrikeAbility::getTargeting() const {
  return targeting_;
}

void RangedStrikeAbility::upgrade() {
  ++level_;
  damage_ += DAMAGE_UPGRADE_STEP;
}

void RangedStrikeAbility::applyEffect(CastContext& ctx) {
  Robot* target = ctx.world.getRobotAt(ctx.targetPos);
  if (target == nullptr) return;

  target->takeDamage(damage_);
  target->addStatus(std::make_shared<BurnStatus>(3, 5));

  if (target->isAlive()) {
    ctx.world.setLastTarget(ctx.targetPos);
  } else {
    ctx.caster.gainExp(Robot::EXP_PER_KILL);
    ctx.world.clearLastTarget();
  }
}