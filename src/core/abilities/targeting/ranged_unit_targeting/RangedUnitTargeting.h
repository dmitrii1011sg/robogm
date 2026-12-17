#ifndef ROBOGM_RANGEDUNITTARGETING_H
#define ROBOGM_RANGEDUNITTARGETING_H

#include <optional>

#include "core/abilities/targeting/ITargetingStrategy.h"

class RangedUnitTargeting : public ITargetingStrategy {
 private:
  int range_;

 public:
  explicit RangedUnitTargeting(int range);

  bool requiresCursor() const override;
  int getRange() const override;
  bool isValidTarget(const World& world, const Robot& caster,
                     Position targetPos) const override;
  std::optional<Position> findAiTarget(const World& world,
                                       const Robot& caster) const override;
};

#endif  // ROBOGM_RANGEDUNITTARGETING_H