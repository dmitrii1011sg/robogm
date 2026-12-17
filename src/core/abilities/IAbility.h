#ifndef ROBOGM_IABILITY_H
#define ROBOGM_IABILITY_H

#include <string>

#include "core/abilities/CastContext.h"
#include "core/abilities/targeting/ITargetingStrategy.h"

class IAbility {
 public:
  virtual ~IAbility() = default;

  virtual std::string getId() const = 0;
  virtual std::string getName() const = 0;
  virtual std::string getDescription() const = 0;
  virtual int getLevel() const = 0;
  virtual int getEnergyCost() const = 0;

  virtual const ITargetingStrategy& getTargeting() const = 0;
  virtual bool use(CastContext& ctx) = 0;
  virtual void upgrade() = 0;
};

#endif  // ROBOGM_IABILITY_H