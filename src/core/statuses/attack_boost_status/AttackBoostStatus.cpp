#include "AttackBoostStatus.h"

#include <algorithm>
#include <stdexcept>

#include "core/entities/robot/Robot.h"

AttackBoostStatus::AttackBoostStatus(int durationTurns, int bonusAttack,
                                     bool alreadyApplied)
    : durationTurns_(durationTurns),
      bonusAttack_(bonusAttack),
      applied_(alreadyApplied) {
  if (durationTurns <= 0 || bonusAttack < 0) {
    throw std::invalid_argument("Invalid AttackBoostStatus parameters");
  }
}

std::string AttackBoostStatus::getId() const { return "attack_boost"; }

std::string AttackBoostStatus::getName() const {
  return "Empower(+" + std::to_string(bonusAttack_) + "ATK," +
         std::to_string(durationTurns_) + "t)";
}

bool AttackBoostStatus::isExpired() const { return durationTurns_ <= 0; }

void AttackBoostStatus::removeBonus(Robot& robot) {
  if (applied_) {
    const int currentAtk = robot.getStats().getAttack();
    robot.getStats().setAttack(std::max(0, currentAtk - bonusAttack_));
    applied_ = false;
  }
}

void AttackBoostStatus::attachTo(Robot& target) {
  if (!applied_) {
    target.getStats().setAttack(target.getStats().getAttack() + bonusAttack_);
    applied_ = true;
  }

  turnEndConn_ = target.onTurnEndEvent().subscribe([this](Robot& robot) {
    if (durationTurns_ > 0) {
      --durationTurns_;
      if (durationTurns_ <= 0) {
        removeBonus(robot);
      }
    }
  });

  clearConn_ = target.onClearStatusesEvent().subscribe(
      [this](Robot& robot) { removeBonus(robot); });
}

bool AttackBoostStatus::tryMergeWith(IStatus& incoming) {
  if (isExpired() || incoming.getId() != getId()) return false;

  const auto& other = static_cast<const AttackBoostStatus&>(incoming);
  if (other.bonusAttack_ != bonusAttack_) return false;

  durationTurns_ += other.durationTurns_;
  return true;
}