#include "HealAbility.h"

#include <memory>

#include "core/entities/robot/Robot.h"
#include "core/statuses/shield_status/ShieldStatus.h"

HealAbility::HealAbility()
    : AbilityBase(BASE_ENERGY_COST),
      targeting_(0, [](const World& /*world*/, const Robot& caster) {
        return caster.getStats().getHp() < caster.getStats().getMaxHp();
      }) {}

std::string HealAbility::getId() const { return "heal"; }

std::string HealAbility::getName() const {
  return "Heal (Lv." + std::to_string(level_) + ")";
}

std::string HealAbility::getDescription() const {
  return "Heal " + std::to_string(healAmount_) +
         " HP (Overheal -> Shield) [Up: +" + std::to_string(HEAL_UPGRADE_STEP) +
         " Heal]";
}

const ITargetingStrategy& HealAbility::getTargeting() const {
  return targeting_;
}

void HealAbility::upgrade() {
  ++level_;
  healAmount_ += HEAL_UPGRADE_STEP;
}

void HealAbility::applyEffect(CastContext& ctx) {
  const int currentHp = ctx.caster.getStats().getHp();
  const int maxHp = ctx.caster.getStats().getMaxHp();
  const int overflow = (currentHp + healAmount_) - maxHp;

  ctx.caster.heal(healAmount_);
  if (overflow > 0) {
    ctx.caster.addStatus(std::make_shared<ShieldStatus>(overflow));
  }
}