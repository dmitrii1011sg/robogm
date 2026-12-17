#include "SlowStatus.h"

#include <stdexcept>

#include "core/entities/robot/Robot.h"

SlowStatus::SlowStatus(int durationTurns) : durationTurns_(durationTurns) {
  if (durationTurns <= 0) {
    throw std::invalid_argument("Slow duration must be > 0");
  }
}

std::string SlowStatus::getId() const { return "slow"; }

std::string SlowStatus::getName() const {
  return "Slow(" + std::to_string(durationTurns_) + "t)";
}

bool SlowStatus::isExpired() const { return durationTurns_ <= 0; }

void SlowStatus::attachTo(Robot& target) {
  target.getStats().consumeMP(target.getStats().getCurrentMP());

  canMoveConn_ = target.onCheckCanMoveEvent().subscribe(
      [](bool& allowed) { allowed = false; });

  turnEndConn_ = target.onTurnEndEvent().subscribe([this](Robot&) {
    if (justApplied_) {
      justApplied_ = false;
      return;
    }
    if (durationTurns_ > 0) {
      --durationTurns_;
    }
  });
}

bool SlowStatus::tryMergeWith(IStatus& incoming) {
  if (isExpired() || incoming.getId() != getId()) return false;

  const auto& other = static_cast<const SlowStatus&>(incoming);
  durationTurns_ += other.durationTurns_;
  return true;
}