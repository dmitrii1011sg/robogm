#ifndef ROBOGM_BURNSTATUS_H
#define ROBOGM_BURNSTATUS_H

#include <string>

#include "core/events/ScopedConnection.h"
#include "core/statuses/IStatus.h"

class BurnStatus : public IStatus {
 private:
  int durationTurns_;
  int damagePerTurn_;
  ScopedConnection turnEndConn_;

 public:
  explicit BurnStatus(int durationTurns = 3, int damagePerTurn = 5);

  std::string getId() const override;
  std::string getName() const override;
  bool isExpired() const override;

  void attachTo(Robot& target) override;
  bool tryMergeWith(IStatus& incoming) override;

  int getDurationTurns() const { return durationTurns_; }
  int getDamagePerTurn() const { return damagePerTurn_; }
};

#endif  // ROBOGM_BURNSTATUS_H