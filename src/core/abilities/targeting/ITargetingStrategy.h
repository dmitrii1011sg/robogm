#ifndef ROBOGM_ITARGETINGSTRATEGY_H
#define ROBOGM_ITARGETINGSTRATEGY_H

#include <optional>

#include "core/geometry/Position.h"

class World;
class Robot;

class ITargetingStrategy {
 public:
  virtual ~ITargetingStrategy() = default;

  virtual bool requiresCursor() const = 0;
  virtual int getRange() const = 0;
  virtual bool isValidTarget(const World& world, const Robot& caster,
                             Position targetPos) const = 0;
  virtual std::optional<Position> findAiTarget(const World& world,
                                               const Robot& caster) const = 0;
};

#endif  // ROBOGM_ITARGETINGSTRATEGY_H