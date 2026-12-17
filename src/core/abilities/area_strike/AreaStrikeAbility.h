#ifndef ROBOGM_AREASTRIKEABILITY_H
#define ROBOGM_AREASTRIKEABILITY_H

#include <string>

#include "core/abilities/AbilityBase.h"
#include "core/abilities/targeting/self_targeting/SelfTargeting.h"

class AreaStrikeAbility : public AbilityBase {
 private:
  static constexpr int BASE_ENERGY_COST = 25;
  static constexpr int BASE_DAMAGE = 15;
  static constexpr int BASE_RADIUS = 1;

  int damage_ = BASE_DAMAGE;
  int radius_ = BASE_RADIUS;
  SelfTargeting targeting_;

 public:
  AreaStrikeAbility();

  std::string getId() const override;
  std::string getName() const override;
  std::string getDescription() const override;
  const ITargetingStrategy& getTargeting() const override;

  void upgrade() override;

 protected:
  void applyEffect(CastContext& ctx) override;
};

#endif  // ROBOGM_AREASTRIKEABILITY_H