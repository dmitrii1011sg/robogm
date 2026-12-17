#ifndef ROBOGM_SHIELDSTATUS_H
#define ROBOGM_SHIELDSTATUS_H

#include <string>

#include "core/events/ScopedConnection.h"
#include "core/statuses/IStatus.h"

class ShieldStatus : public IStatus {
 private:
  int shieldPoints_;
  ScopedConnection takeDamageConn_;

 public:
  explicit ShieldStatus(int shieldPoints);

  std::string getId() const override;
  std::string getName() const override;
  bool isExpired() const override;

  void attachTo(Robot& target) override;
  bool tryMergeWith(IStatus& incoming) override;

  int getShieldPoints() const { return shieldPoints_; }
};

#endif  // ROBOGM_SHIELDSTATUS_H