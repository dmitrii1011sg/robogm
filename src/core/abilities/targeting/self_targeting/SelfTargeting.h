#ifndef ROBOGM_SELFTARGETING_H
#define ROBOGM_SELFTARGETING_H

#include <functional>
#include <optional>

#include "core/abilities/targeting/ITargetingStrategy.h"

class SelfTargeting : public ITargetingStrategy {
 public:
  using AiCondition = std::function<bool(const World&, const Robot&)>;

 private:
  int radius_;
  AiCondition aiCondition_;

 public:
  explicit SelfTargeting(int radius = 0, AiCondition aiCondition = nullptr);

  bool requiresCursor() const override;
  void setRadius(int radius);
  int getRange() const override;
  bool isValidTarget(const World& world, const Robot& caster,
                     Position targetPos) const override;
  std::optional<Position> findAiTarget(const World& world,
                                       const Robot& caster) const override;
};

#endif  // ROBOGM_SELFTARGETING_H