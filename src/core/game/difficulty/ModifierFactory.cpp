#include "ModifierFactory.h"

#include <algorithm>
#include <stdexcept>

#include "core/game/difficulty/modifiers/KeepStatusesModifier.h"
#include "core/game/difficulty/modifiers/NoAbilityUpgradesModifier.h"
#include "core/game/difficulty/modifiers/RandomStatusEveryTurnModifier.h"
#include "core/game/difficulty/modifiers/SingleAbilityPerTurnModifier.h"

std::vector<std::shared_ptr<IModifier>> ModifierFactory::createRandomModifiers(
    Difficulty difficulty) {
  int count = 0;
  if (difficulty == Difficulty::Normal) count = 1;
  if (difficulty == Difficulty::Hard) count = 2;
  if (count == 0) return {};

  std::vector<std::shared_ptr<IModifier>> pool = {
      std::make_shared<SingleAbilityPerTurnModifier>(),
      std::make_shared<RandomStatusEveryTurnModifier>(),
      std::make_shared<KeepStatusesModifier>(),
      std::make_shared<NoAbilityUpgradesModifier>()};

  std::shuffle(pool.begin(), pool.end(), rng_);
  pool.resize(count);
  return pool;
}

std::shared_ptr<IModifier> ModifierFactory::createById(
    const std::string& id) const {
  if (id == "single_ability") {
    return std::make_shared<SingleAbilityPerTurnModifier>();
  }
  if (id == "random_status") {
    return std::make_shared<RandomStatusEveryTurnModifier>();
  }
  if (id == "keep_statuses") {
    return std::make_shared<KeepStatusesModifier>();
  }
  if (id == "no_upgrades") {
    return std::make_shared<NoAbilityUpgradesModifier>();
  }
  throw std::runtime_error("Unknown modifier id: " + id);
}