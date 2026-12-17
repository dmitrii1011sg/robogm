#include "FreeCellTargeting.h"

#include <stdexcept>

#include "core/entities/robot/Robot.h"
#include "engine/World.h"

FreeCellTargeting::FreeCellTargeting(int range) : range_(range) {
  if (range <= 0) {
    throw std::invalid_argument("FreeCellTargeting range must be > 0");
  }
}

bool FreeCellTargeting::requiresCursor() const { return true; }

int FreeCellTargeting::getRange() const { return range_; }

bool FreeCellTargeting::isValidTarget(const World& world, const Robot& caster,
                                      Position targetPos) const {
  if (caster.getPosition().distanceTo(targetPos) > range_) return false;
  const Grid& grid = world.getGrid();
  if (!grid.isValidPosition(targetPos)) return false;
  if (!grid.getCell(targetPos).isWalkable()) return false;
  return world.getRobotAt(targetPos) == nullptr;
}

std::optional<Position> FreeCellTargeting::findAiTarget(
    const World& world, const Robot& caster) const {
  if (!caster.canMove()) return std::nullopt;

  const Position playerPos = world.getPlayerManager().getPlayer().getPosition();
  const Position origin = caster.getPosition();

  if (origin.distanceTo(playerPos) <= 1) {
    return std::nullopt;
  }

  Position bestPos = origin;
  int bestDist = origin.distanceTo(playerPos);

  for (int dy = -range_; dy <= range_; ++dy) {
    for (int dx = -range_; dx <= range_; ++dx) {
      const Position candidate = origin.translated(dx, dy);
      if (!isValidTarget(world, caster, candidate)) continue;

      const int dist = candidate.distanceTo(playerPos);
      if (dist < bestDist) {
        bestDist = dist;
        bestPos = candidate;
      }
    }
  }

  if (bestPos == origin) return std::nullopt;
  return bestPos;
}
