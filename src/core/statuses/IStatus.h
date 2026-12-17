#ifndef ROBOGM_ISTATUS_H
#define ROBOGM_ISTATUS_H

#include <string>

class Robot;

class IStatus {
 public:
  virtual ~IStatus() = default;

  virtual std::string getId() const = 0;
  virtual std::string getName() const = 0;
  virtual bool isExpired() const = 0;

  virtual void attachTo(Robot& target) = 0;
  virtual bool tryMergeWith(IStatus& incoming) = 0;
};

#endif  // ROBOGM_ISTATUS_H