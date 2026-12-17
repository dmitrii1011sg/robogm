#ifndef ROBOGM_KEEPSTATUSESMODIFIER_H
#define ROBOGM_KEEPSTATUSESMODIFIER_H

#include <string>

#include "core/game/difficulty/IModifier.h"

class KeepStatusesModifier : public IModifier {
 public:
  void apply(Robot&) override {}
  std::string getId() const override { return "keep_statuses"; }
  bool keepsStatusesBetweenLevels() const override { return true; }
};

#endif  // ROBOGM_KEEPSTATUSESMODIFIER_H