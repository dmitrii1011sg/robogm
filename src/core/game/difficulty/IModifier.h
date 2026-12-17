#ifndef ROBOGM_IMODIFIER_H
#define ROBOGM_IMODIFIER_H

#include "core/entities/robot/Robot.h"

class IModifier {
 public:
  virtual ~IModifier() = default;

  virtual std::string getId() const = 0;

  virtual void apply(Robot& player) = 0;

  virtual bool keepsStatusesBetweenLevels() const { return false; }
  virtual bool blocksAbilityUpgrades() const { return false; }
};

#endif  // ROBOGM_IMODIFIER_H