#include "OverloadStatus.h"

#include "core/entities/robot/Robot.h"

std::string OverloadStatus::getId() const { return "overload"; }

std::string OverloadStatus::getName() const { return "Overload"; }

bool OverloadStatus::isExpired() const { return expired_; }

void OverloadStatus::attachTo(Robot& target) {
  tryUseAbilityConn_ =
      target.onTryUseAbilityEvent().subscribe([this](Robot&, bool& cancel) {
        if (!expired_) {
          cancel = true;
          expired_ = true;
        }
      });
}

bool OverloadStatus::tryMergeWith(IStatus& incoming) {
  return !expired_ && incoming.getId() == getId();
}
