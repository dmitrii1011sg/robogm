#ifndef ROBOGM_ABILITYBASE_H
#define ROBOGM_ABILITYBASE_H

#include "core/abilities/IAbility.h"

class AbilityBase : public IAbility {
 protected:
  int level_;
  int energyCost_;

  virtual void applyEffect(CastContext& ctx) = 0;

 public:
  explicit AbilityBase(int energyCost, int level = 1);

  int getLevel() const override { return level_; }
  int getEnergyCost() const override { return energyCost_; }

  bool use(CastContext& ctx) final override;
};

#endif  // ROBOGM_ABILITYBASE_H