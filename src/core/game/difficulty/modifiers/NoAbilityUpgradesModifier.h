#ifndef ROBOGM_NOABILITYUPGRADESMODIFIER_H
#define ROBOGM_NOABILITYUPGRADESMODIFIER_H

#include <string>

#include "core/game/difficulty/IModifier.h"

class NoAbilityUpgradesModifier : public IModifier {
 public:
  void apply(Robot&) override {}
  std::string getId() const override { return "no_upgrades"; }
  bool blocksAbilityUpgrades() const override { return true; }
};

#endif  // ROBOGM_NOABILITYUPGRADESMODIFIER_H