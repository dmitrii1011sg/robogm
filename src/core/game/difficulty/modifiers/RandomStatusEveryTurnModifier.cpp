#include "RandomStatusEveryTurnModifier.h"

#include <memory>

#include "core/statuses/burn_status/BurnStatus.h"
#include "core/statuses/overload_status/OverloadStatus.h"
#include "core/statuses/slow_status/SlowStatus.h"

void RandomStatusEveryTurnModifier::apply(Robot& player) {
  connection_ = player.onTurnEndEvent().subscribe([this](Robot& r) {
    std::uniform_int_distribution<int> dist(0, 2);
    switch (dist(rng_)) {
      case 0:
        r.addStatus(std::make_shared<BurnStatus>(1, 5));
        break;
      case 1:
        r.addStatus(std::make_shared<SlowStatus>(1));
        break;
      case 2:
        r.addStatus(std::make_shared<OverloadStatus>());
        break;
    }
  });
}

std::string RandomStatusEveryTurnModifier::getId() const {
  return "random_status";
}