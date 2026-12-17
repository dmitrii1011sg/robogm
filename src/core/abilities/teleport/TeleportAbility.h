#ifndef ROBOGM_TELEPORTABILITY_H
#define ROBOGM_TELEPORTABILITY_H

#include <string>

#include "core/abilities/AbilityBase.h"
#include "core/abilities/targeting/free_cell_targeting/FreeCellTargeting.h"

class TeleportAbility : public AbilityBase {
 private:
  static constexpr int BASE_ENERGY_COST = 20;
  static constexpr int MIN_ENERGY_COST = 5;
  static constexpr int ENERGY_COST_STEP = 5;
  static constexpr int BASE_RANGE = 5;

  int range_ = BASE_RANGE;
  FreeCellTargeting targeting_;

 public:
  TeleportAbility();

  std::string getId() const override;
  std::string getName() const override;
  std::string getDescription() const override;
  const ITargetingStrategy& getTargeting() const override;

  void upgrade() override;

 protected:
  void applyEffect(CastContext& ctx) override;
};

#endif  // ROBOGM_TELEPORTABILITY_H