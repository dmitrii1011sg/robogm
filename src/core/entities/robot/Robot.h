#ifndef ROBOGM_ROBOT_H
#define ROBOGM_ROBOT_H

#include <memory>
#include <vector>

#include "core/abilities/IAbility.h"
#include "core/entities/common/Stats.h"
#include "core/entities/common/Team.h"
#include "core/events/Event.h"
#include "core/geometry/Position.h"
#include "core/statuses/IStatus.h"

class Inventory;

class Robot {
 private:
  Position position_;
  Stats stats_;
  Team team_;
  int pendingRankUps_ = 0;
  std::shared_ptr<Inventory> inventory_ = nullptr;

  std::vector<std::shared_ptr<IStatus>> statuses_;
  std::vector<std::shared_ptr<IAbility>> abilities_;

  Event<Robot&> onTurnEndEvent_;
  Event<int&> onTakeDamageEvent_;
  Event<Robot&, bool&> onTryUseAbilityEvent_;
  Event<bool&> onCheckCanMoveEvent_;
  Event<Robot&> onClearStatusesEvent_;
  Event<int> onRankUpEvent_;

  void attack(Robot& target);
  void healTarget(Robot& target);

 public:
  static constexpr int EXP_PER_KILL = 50;
  static constexpr int RANK_HP_BONUS = 20;
  static constexpr int RANK_ATTACK_BONUS = 5;
  static constexpr int RANK_ENERGY_BONUS = 10;

  Robot(Position pos, Stats stats, Team team);

  Robot(const Robot&) = delete;
  Robot& operator=(const Robot&) = delete;
  Robot(Robot&&) = default;
  Robot& operator=(Robot&&) = default;

  Position getPosition() const { return position_; }
  void setPosition(Position pos) { position_ = pos; }

  const Stats& getStats() const { return stats_; }
  Stats& getStats() { return stats_; }
  Team getTeam() const { return team_; }
  bool isAlive() const { return stats_.isAlive(); }

  void setInventory(std::shared_ptr<Inventory> inv) {
    inventory_ = std::move(inv);
  }
  std::shared_ptr<Inventory> getInventory() const { return inventory_; }

  void takeDamage(int amount);
  void heal(int amount);

  bool isEnemyWith(const Robot& target) const;
  bool isFriendlyWith(const Robot& target) const;

  void interactWith(Robot& target);
  void gainExp(int amount);
  void promoteToRank(int targetRank);
  void onTurnEnd();

  int getPendingRankUps() const { return pendingRankUps_; }
  void setPendingRankUps(int count) { pendingRankUps_ = count > 0 ? count : 0; }
  void consumePendingRankUp() {
    if (pendingRankUps_ > 0) --pendingRankUps_;
  }

  void addStatus(std::shared_ptr<IStatus> status);
  void removeExpiredStatuses();
  void clearStatuses();
  const std::vector<std::shared_ptr<IStatus>>& getStatuses() const {
    return statuses_;
  }

  bool canMove() const;
  bool tryCastAbilityTrigger();

  void addAbility(std::shared_ptr<IAbility> ability);
  const std::vector<std::shared_ptr<IAbility>>& getAbilities() const {
    return abilities_;
  }
  std::vector<std::shared_ptr<IAbility>>& getAbilitiesMut() {
    return abilities_;
  }
  bool hasAbility(const std::string& abilityId) const;

  void prepareForNextLevel(bool keepStatuses = false);

  Event<Robot&>& onTurnEndEvent() { return onTurnEndEvent_; }
  Event<int&>& onTakeDamageEvent() { return onTakeDamageEvent_; }
  Event<Robot&, bool&>& onTryUseAbilityEvent() { return onTryUseAbilityEvent_; }
  Event<bool&>& onCheckCanMoveEvent() { return onCheckCanMoveEvent_; }
  Event<Robot&>& onClearStatusesEvent() { return onClearStatusesEvent_; }
  const Event<int>& onRankUpEvent() const { return onRankUpEvent_; }
};

#endif  // ROBOGM_ROBOT_H