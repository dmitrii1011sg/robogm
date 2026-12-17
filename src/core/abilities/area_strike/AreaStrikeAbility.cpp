#include "AreaStrikeAbility.h"

#include <memory>

#include "core/entities/robot/Robot.h"
#include "core/statuses/overload_status/OverloadStatus.h"
#include "engine/World.h"

AreaStrikeAbility::AreaStrikeAbility()
    : AbilityBase(BASE_ENERGY_COST),
      targeting_(BASE_RADIUS, [this](const World& world, const Robot& caster) {
        const Position center = caster.getPosition();
        for (int dy = -radius_; dy <= radius_; ++dy) {
          for (int dx = -radius_; dx <= radius_; ++dx) {
            if (dx == 0 && dy == 0) continue;
            const Position pos = center.translated(dx, dy);
            if (!world.getGrid().isValidPosition(pos)) continue;

            const Robot* target = world.getRobotAt(pos);
            if (target != nullptr && target->isAlive() &&
                caster.isEnemyWith(*target)) {
              return true;
            }
          }
        }
        return false;
      }) {}

std::string AreaStrikeAbility::getId() const { return "area_strike"; }

std::string AreaStrikeAbility::getName() const {
  return "Area Strike (Lv." + std::to_string(level_) + ")";
}

std::string AreaStrikeAbility::getDescription() const {
  return "DMG " + std::to_string(damage_) + " in radius " +
         std::to_string(radius_) + " + Overload [Up: +1 Radius]";
}

const ITargetingStrategy& AreaStrikeAbility::getTargeting() const {
  return targeting_;
}

void AreaStrikeAbility::upgrade() {
  ++level_;
  ++radius_;
  targeting_.setRadius(radius_);
}

void AreaStrikeAbility::applyEffect(CastContext& ctx) {
  const Position center = ctx.caster.getPosition();
  const Grid& grid = ctx.world.getGrid();

  for (int dy = -radius_; dy <= radius_; ++dy) {
    for (int dx = -radius_; dx <= radius_; ++dx) {
      if (dx == 0 && dy == 0) continue;

      const Position checkPos = center.translated(dx, dy);
      if (!grid.isValidPosition(checkPos)) continue;

      Robot* target = ctx.world.getRobotAt(checkPos);
      if (target != nullptr && target->isAlive() &&
          ctx.caster.isEnemyWith(*target)) {
        target->takeDamage(damage_);
        target->addStatus(std::make_shared<OverloadStatus>());
        if (target->isAlive()) {
          ctx.world.setLastTarget(checkPos);
        } else {
          ctx.caster.gainExp(Robot::EXP_PER_KILL);
        }
      }
    }
  }
}