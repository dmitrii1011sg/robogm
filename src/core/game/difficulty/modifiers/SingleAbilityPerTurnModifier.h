#ifndef ROBOGM_SINGLEABILITYPERTURNMODIFIER_H
#define ROBOGM_SINGLEABILITYPERTURNMODIFIER_H

#include <memory>
#include <string>
#include <vector>

#include "core/events/ScopedConnection.h"
#include "core/game/difficulty/IModifier.h"

class SingleAbilityPerTurnModifier : public IModifier {
 private:
  std::shared_ptr<int> castsThisTurn_ = std::make_shared<int>(0);
  std::vector<ScopedConnection> connections_;

 public:
  void apply(Robot& player) override;
  std::string getId() const override;
};

#endif  // ROBOGM_SINGLEABILITYPERTURNMODIFIER_H