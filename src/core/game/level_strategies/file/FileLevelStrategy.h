#ifndef ROBOGM_FILELEVELSTRATEGY_H
#define ROBOGM_FILELEVELSTRATEGY_H

#include <random>
#include <string>
#include <vector>

#include "core/game/level_strategies/ILevelStrategy.h"
#include "core/map/map_generator/MapGenerator.h"

class FileLevelStrategy : public ILevelStrategy {
 private:
  struct LevelTemplate {
    int width = 0;
    int height = 0;
    std::vector<std::string> rows;
  };

  std::string filePath_;
  std::vector<LevelTemplate> templates_;
  std::mt19937 randomEngine_;

  void loadFromFile();

 public:
  explicit FileLevelStrategy(std::string filePath,
                             unsigned int seed = std::random_device{}());

  bool hasNextLevel(int currentLevel) const override;
  MapData createLevel(int levelNumber,
                      Difficulty difficulty = Difficulty::Easy) override;
};

#endif  // ROBOGM_FILELEVELSTRATEGY_H