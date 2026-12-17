#ifndef ROBOGM_RANGEDSTRIKEABILITY_H
#define ROBOGM_RANGEDSTRIKEABILITY_H

#include <string>

#include "core/abilities/AbilityBase.h"
#include "core/abilities/targeting/ranged_unit_targeting/RangedUnitTargeting.h"

class RangedStrikeAbility : public AbilityBase {
 private:
  static constexpr int BASE_ENERGY_COST = 20;
  static constexpr int BASE_DAMAGE = 20;
  static constexpr int BASE_RANGE = 3;
  static constexpr int DAMAGE_UPGRADE_STEP = 10;

  int damage_ = BASE_DAMAGE;
  int range_ = BASE_RANGE;
  RangedUnitTargeting targeting_;

 public:
  RangedStrikeAbility();

  std::string getId() const override;
  std::string getName() const override;
  std::string getDescription() const override;
  const ITargetingStrategy& getTargeting() const override;

  void upgrade() override;

 protected:
  void applyEffect(CastContext& ctx) override;
};

#endif  // ROBOGM_RANGEDSTRIKEABILITY_H