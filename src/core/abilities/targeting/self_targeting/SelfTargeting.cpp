#include "SelfTargeting.h"

#include <utility>

#include "core/entities/robot/Robot.h"

SelfTargeting::SelfTargeting(int radius, AiCondition aiCondition)
    : radius_(radius), aiCondition_(std::move(aiCondition)) {}

bool SelfTargeting::requiresCursor() const { return false; }

int SelfTargeting::getRange() const { return radius_; }

bool SelfTargeting::isValidTarget(const World& /*world*/, const Robot& caster,
                                  Position targetPos) const {
  return targetPos == caster.getPosition();
}

std::optional<Position> SelfTargeting::findAiTarget(const World& world,
                                                    const Robot& caster) const {
  if (aiCondition_ && !aiCondition_(world, caster)) {
    return std::nullopt;
  }
  return caster.getPosition();
}

void SelfTargeting::setRadius(int radius) { radius_ = radius; }