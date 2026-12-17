#ifndef ROBOGM_HEALABILITY_H
#define ROBOGM_HEALABILITY_H

#include <string>

#include "core/abilities/AbilityBase.h"
#include "core/abilities/targeting/self_targeting/SelfTargeting.h"

class HealAbility : public AbilityBase {
 private:
  static constexpr int BASE_ENERGY_COST = 25;
  static constexpr int BASE_HEAL_AMOUNT = 15;
  static constexpr int HEAL_UPGRADE_STEP = 10;

  int healAmount_ = BASE_HEAL_AMOUNT;
  SelfTargeting targeting_;

 public:
  HealAbility();

  std::string getId() const override;
  std::string getName() const override;
  std::string getDescription() const override;
  const ITargetingStrategy& getTargeting() const override;

  void upgrade() override;

 protected:
  void applyEffect(CastContext& ctx) override;
};

#endif  // ROBOGM_HEALABILITY_H