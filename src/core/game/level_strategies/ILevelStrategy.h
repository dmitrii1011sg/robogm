#ifndef ROBOGM_ILEVELSTRATEGY_H
#define ROBOGM_ILEVELSTRATEGY_H

#include "core/map/map_generator/MapGenerator.h"

class ILevelStrategy {
 public:
  virtual ~ILevelStrategy() = default;

  virtual bool hasNextLevel(int currentLevel) const = 0;
  virtual MapData createLevel(int levelNumber,
                              Difficulty difficulty = Difficulty::Easy) = 0;
};

#endif  // ROBOGM_ILEVELSTRATEGY_H