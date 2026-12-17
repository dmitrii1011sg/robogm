#include "Robot.h"

#include <algorithm>

Robot::Robot(Position pos, Stats stats, Team team)
    : position_(pos), stats_(stats), team_(team) {}

bool Robot::isEnemyWith(const Robot& target) const {
  if (team_ == Team::NEUTRAL || target.team_ == Team::NEUTRAL) return false;
  return team_ != target.team_;
}

bool Robot::isFriendlyWith(const Robot& target) const {
  return team_ == target.team_;
}

void Robot::takeDamage(int amount) {
  if (amount <= 0) return;

  onTakeDamageEvent_.notify(amount);
  stats_.takeDamage(amount);
  removeExpiredStatuses();
}

void Robot::heal(int amount) { stats_.heal(amount); }

void Robot::interactWith(Robot& target) {
  if (&target == this || !target.isAlive() || !isAlive()) return;

  if (isEnemyWith(target)) {
    attack(target);
  } else if (isFriendlyWith(target)) {
    healTarget(target);
  }
}

void Robot::attack(Robot& target) {
  target.takeDamage(stats_.getAttack());
  if (!target.isAlive()) {
    gainExp(EXP_PER_KILL);
  }
}

void Robot::healTarget(Robot& target) { target.heal(stats_.getAttack()); }

void Robot::gainExp(int amount) {
  if (amount <= 0) return;
  if (stats_.addExp(amount)) {
    while (stats_.getExp() >= stats_.getExpToNextRank()) {
      stats_.applyRankUpBonus(RANK_HP_BONUS, RANK_ATTACK_BONUS,
                              RANK_ENERGY_BONUS);
      if (team_ == Team::PLAYER) {
        ++pendingRankUps_;
      }
      onRankUpEvent_.notify(stats_.getRank());
    }
  }
}

void Robot::promoteToRank(int targetRank) {
  while (stats_.getRank() < targetRank) {
    stats_.addExp(stats_.getExpToNextRank());
    stats_.applyRankUpBonus(RANK_HP_BONUS, RANK_ATTACK_BONUS,
                            RANK_ENERGY_BONUS);
  }
}

void Robot::addStatus(std::shared_ptr<IStatus> newStatus) {
  if (!newStatus) return;

  for (auto& existing : statuses_) {
    if (existing->tryMergeWith(*newStatus)) {
      removeExpiredStatuses();
      return;
    }
  }

  newStatus->attachTo(*this);
  if (!newStatus->isExpired()) {
    statuses_.push_back(std::move(newStatus));
  }
  removeExpiredStatuses();
}

void Robot::removeExpiredStatuses() {
  std::erase_if(statuses_, [](const auto& s) { return s->isExpired(); });
}

bool Robot::canMove() const {
  bool allowed = true;
  onCheckCanMoveEvent_.notify(allowed);
  return allowed;
}

bool Robot::tryCastAbilityTrigger() {
  bool cancel = false;
  onTryUseAbilityEvent_.notify(*this, cancel);
  removeExpiredStatuses();
  return !cancel;
}

void Robot::onTurnEnd() {
  onTurnEndEvent_.notify(*this);
  removeExpiredStatuses();

  stats_.restoreAllEnergy();
  stats_.restoreAllMP();
}

void Robot::addAbility(std::shared_ptr<IAbility> ability) {
  if (!ability || hasAbility(ability->getId())) return;
  abilities_.push_back(std::move(ability));
}

bool Robot::hasAbility(const std::string& abilityId) const {
  return std::any_of(abilities_.begin(), abilities_.end(),
                     [&abilityId](const auto& ability) {
                       return ability->getId() == abilityId;
                     });
}

void Robot::clearStatuses() {
  onClearStatusesEvent_.notify(*this);
  statuses_.clear();
}

void Robot::prepareForNextLevel(bool keepStatuses) {
  if (!keepStatuses) {
    clearStatuses();
  }
  stats_.restoreAllEnergy();
  stats_.restoreAllMP();
}