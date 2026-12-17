#ifndef ROBOGM_MODIFIERFACTORY_H
#define ROBOGM_MODIFIERFACTORY_H

#include <memory>
#include <random>
#include <string>
#include <vector>

#include "core/game/difficulty/Difficulty.h"
#include "core/game/difficulty/IModifier.h"

class ModifierFactory {
 private:
  std::mt19937 rng_{std::random_device{}()};

 public:
  std::vector<std::shared_ptr<IModifier>> createRandomModifiers(
      Difficulty difficulty);
  std::shared_ptr<IModifier> createById(const std::string& id) const;
};

#endif  // ROBOGM_MODIFIERFACTORY_H