#ifndef ROBOGM_OVERLOADSTATUS_H
#define ROBOGM_OVERLOADSTATUS_H

#include <string>

#include "core/events/ScopedConnection.h"
#include "core/statuses/IStatus.h"

class OverloadStatus : public IStatus {
 private:
  bool expired_ = false;
  ScopedConnection tryUseAbilityConn_;

 public:
  OverloadStatus() = default;

  std::string getId() const override;
  std::string getName() const override;
  bool isExpired() const override;

  void attachTo(Robot& target) override;
  bool tryMergeWith(IStatus& incoming) override;
};

#endif  // ROBOGM_OVERLOADSTATUS_H