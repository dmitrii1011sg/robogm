#ifndef ROBOGM_RANDOMSTATUSEVERYTURNMODIFIER_H
#define ROBOGM_RANDOMSTATUSEVERYTURNMODIFIER_H

#include <random>
#include <string>

#include "core/events/ScopedConnection.h"
#include "core/game/difficulty/IModifier.h"

class RandomStatusEveryTurnModifier : public IModifier {
 private:
  ScopedConnection connection_;
  std::mt19937 rng_{std::random_device{}()};

 public:
  void apply(Robot& player) override;
  std::string getId() const override;
};

#endif  // ROBOGM_RANDOMSTATUSEVERYTURNMODIFIER_H