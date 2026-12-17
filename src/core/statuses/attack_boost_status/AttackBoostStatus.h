#ifndef ROBOGM_ATTACKBOOSTSTATUS_H
#define ROBOGM_ATTACKBOOSTSTATUS_H

#include <string>

#include "core/events/ScopedConnection.h"
#include "core/statuses/IStatus.h"

class AttackBoostStatus : public IStatus {
 private:
  int durationTurns_;
  int bonusAttack_;
  bool applied_ = false;
  ScopedConnection turnEndConn_;
  ScopedConnection clearConn_;

  void removeBonus(Robot& robot);

 public:
  explicit AttackBoostStatus(int durationTurns = 3, int bonusAttack = 8,
                             bool alreadyApplied = false);

  std::string getId() const override;
  std::string getName() const override;
  bool isExpired() const override;

  void attachTo(Robot& target) override;
  bool tryMergeWith(IStatus& incoming) override;

  int getDurationTurns() const { return durationTurns_; }
  int getBonusAttack() const { return bonusAttack_; }
};

#endif  // ROBOGM_ATTACKBOOSTSTATUS_H