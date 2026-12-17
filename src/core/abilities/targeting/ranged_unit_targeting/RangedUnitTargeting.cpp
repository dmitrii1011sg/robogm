#include "RangedUnitTargeting.h"

#include <stdexcept>

#include "core/entities/robot/Robot.h"
#include "engine/World.h"

RangedUnitTargeting::RangedUnitTargeting(int range) : range_(range) {
  if (range <= 0) {
    throw std::invalid_argument("RangedUnitTargeting range must be > 0");
  }
}

bool RangedUnitTargeting::requiresCursor() const { return true; }

int RangedUnitTargeting::getRange() const { return range_; }

bool RangedUnitTargeting::isValidTarget(const World& world, const Robot& caster,
                                        Position targetPos) const {
  if (caster.getPosition().distanceTo(targetPos) > range_) return false;
  const Robot* target = world.getRobotAt(targetPos);
  return target != nullptr && target->isAlive() && caster.isEnemyWith(*target);
}

std::optional<Position> RangedUnitTargeting::findAiTarget(
    const World& world, const Robot& caster) const {
  const Position origin = caster.getPosition();
  for (int dy = -range_; dy <= range_; ++dy) {
    for (int dx = -range_; dx <= range_; ++dx) {
      const Position candidate = origin.translated(dx, dy);
      if (world.getGrid().isValidPosition(candidate) &&
          isValidTarget(world, caster, candidate)) {
        return candidate;
      }
    }
  }
  return std::nullopt;
}