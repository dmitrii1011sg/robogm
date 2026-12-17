#ifndef ROBOGM_RANDOMFINITELEVELSTRATEGY_H
#define ROBOGM_RANDOMFINITELEVELSTRATEGY_H

#include <stdexcept>

#include "core/map/map_generator/MapGenerator.h"

template <int MaxLevels>
class RandomFiniteLevelStrategy : public ILevelStrategy {
  static_assert(MaxLevels > 0, "MaxLevels must be greater than 0");

 private:
  int width_;
  int height_;
  MapGenerator generator_;

 public:
  RandomFiniteLevelStrategy(int width, int height,
                            unsigned int seed = std::random_device{}())
      : width_(width), height_(height), generator_(seed) {
    if (width <= 0 || height <= 0) {
      throw std::invalid_argument("Map dimensions must be positive");
    }
  }

  bool hasNextLevel(int currentLevel) const override {
    return currentLevel < MaxLevels;
  }

  MapData createLevel(int levelNumber,
                      Difficulty difficulty = Difficulty::Easy) override {
    return generator_.generate(width_, height_, levelNumber, difficulty);
  }
};

#endif  // ROBOGM_RANDOMFINITELEVELSTRATEGY_H