#ifndef ROBOGM_FREECELLTARGETING_H
#define ROBOGM_FREECELLTARGETING_H

#include <optional>

#include "core/abilities/targeting/ITargetingStrategy.h"

class FreeCellTargeting : public ITargetingStrategy {
 private:
  int range_;

 public:
  explicit FreeCellTargeting(int range);

  bool requiresCursor() const override;
  int getRange() const override;
  bool isValidTarget(const World& world, const Robot& caster,
                     Position targetPos) const override;
  std::optional<Position> findAiTarget(const World& world,
                                       const Robot& caster) const override;
};

#endif  // ROBOGM_FREECELLTARGETING_H