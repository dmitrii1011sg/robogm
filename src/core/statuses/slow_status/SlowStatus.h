#ifndef ROBOGM_SLOWSTATUS_H
#define ROBOGM_SLOWSTATUS_H

#include <string>

#include "core/events/ScopedConnection.h"
#include "core/statuses/IStatus.h"

class SlowStatus : public IStatus {
 private:
  bool justApplied_ = true;
  int durationTurns_;
  ScopedConnection canMoveConn_;
  ScopedConnection turnEndConn_;

 public:
  explicit SlowStatus(int durationTurns = 1);

  std::string getId() const override;
  std::string getName() const override;
  bool isExpired() const override;

  void attachTo(Robot& target) override;
  bool tryMergeWith(IStatus& incoming) override;

  int getDurationTurns() const { return durationTurns_; }
  bool isJustApplied() const { return justApplied_; }
  void setJustApplied(bool val) { justApplied_ = val; }
};

#endif  // ROBOGM_SLOWSTATUS_H