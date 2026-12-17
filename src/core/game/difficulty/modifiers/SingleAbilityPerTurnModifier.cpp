#include "SingleAbilityPerTurnModifier.h"

void SingleAbilityPerTurnModifier::apply(Robot& player) {
  connections_.push_back(player.onTryUseAbilityEvent().subscribe(
      [uses = castsThisTurn_](Robot&, bool& cancel) {
        if (*uses >= 1) {
          cancel = true;
        } else {
          ++(*uses);
        }
      }));

  connections_.push_back(player.onTurnEndEvent().subscribe(
      [uses = castsThisTurn_](Robot&) { *uses = 0; }));
}

std::string SingleAbilityPerTurnModifier::getId() const {
  return "single_ability";
}