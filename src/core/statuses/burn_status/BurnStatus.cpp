#include "BurnStatus.h"

#include <algorithm>
#include <stdexcept>

#include "core/entities/robot/Robot.h"

BurnStatus::BurnStatus(int durationTurns, int damagePerTurn)
    : durationTurns_(durationTurns), damagePerTurn_(damagePerTurn) {
  if (durationTurns <= 0 || damagePerTurn < 0) {
    throw std::invalid_argument("Invalid BurnStatus parameters");
  }
}

std::string BurnStatus::getId() const { return "burn"; }

std::string BurnStatus::getName() const {
  return "Burn(" + std::to_string(durationTurns_) + "t)";
}

bool BurnStatus::isExpired() const { return durationTurns_ <= 0; }

void BurnStatus::attachTo(Robot& target) {
  turnEndConn_ = target.onTurnEndEvent().subscribe([this](Robot& robot) {
    if (durationTurns_ > 0) {
      robot.takeDamage(damagePerTurn_);
      --durationTurns_;
    }
  });
}

bool BurnStatus::tryMergeWith(IStatus& incoming) {
  if (isExpired() || incoming.getId() != getId()) return false;

  const auto& other = static_cast<const BurnStatus&>(incoming);
  durationTurns_ += other.durationTurns_;
  damagePerTurn_ = std::max(damagePerTurn_, other.damagePerTurn_);
  return true;
}