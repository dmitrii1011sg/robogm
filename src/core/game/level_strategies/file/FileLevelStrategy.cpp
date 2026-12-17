#include "FileLevelStrategy.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

#include "core/abilities/heal/HealAbility.h"
#include "core/abilities/teleport/TeleportAbility.h"

FileLevelStrategy::FileLevelStrategy(std::string filePath, unsigned int seed)
    : filePath_(std::move(filePath)), randomEngine_(seed) {
  loadFromFile();
  if (templates_.empty()) {
    throw std::runtime_error("No levels loaded from file: " + filePath_);
  }
}

void FileLevelStrategy::loadFromFile() {
  std::ifstream file(filePath_);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open levels file: " + filePath_);
  }

  std::string line;
  while (std::getline(file, line)) {
    if (line.empty() || line[0] == '#') continue;

    std::istringstream header(line);
    int width = 0;
    int height = 0;
    if (!(header >> width >> height) || width < 3 || height < 3) {
      throw std::runtime_error("Invalid level header in file: " + filePath_);
    }

    LevelTemplate tpl{width, height, {}};
    tpl.rows.reserve(height);

    for (int y = 0; y < height; ++y) {
      if (!std::getline(file, line) || static_cast<int>(line.size()) < width) {
        throw std::runtime_error("Unexpected EOF or short row in level file");
      }
      tpl.rows.push_back(line.substr(0, width));
    }

    templates_.push_back(std::move(tpl));
  }
}

bool FileLevelStrategy::hasNextLevel(int currentLevel) const {
  return currentLevel < static_cast<int>(templates_.size());
}

MapData FileLevelStrategy::createLevel(int levelNumber, Difficulty difficulty) {
  if (levelNumber < 1 || levelNumber > static_cast<int>(templates_.size())) {
    throw std::out_of_range("Level number out of range");
  }

  const LevelTemplate& tpl = templates_[levelNumber - 1];
  MapData data(tpl.width, tpl.height);

  std::uniform_int_distribution<int> abilityDist(0, 1);
  const int extraRank = (difficulty == Difficulty::Normal) ? 1
                        : (difficulty == Difficulty::Hard) ? 2
                                                           : 0;

  for (int y = 0; y < tpl.height; ++y) {
    for (int x = 0; x < tpl.width; ++x) {
      const Position pos(x, y);
      const char tile = tpl.rows[y][x];

      if (tile == '#') {
        data.grid.getCell(pos).setWalkable(false);
      } else if (tile == 'P') {
        data.playerSpawn = pos;
      } else if (tile == 'E') {
        Robot enemy(pos, Stats(40, 4, 20), Team::ENEMY);
        enemy.promoteToRank(1 + extraRank);
        if (abilityDist(randomEngine_) == 0) {
          enemy.addAbility(std::make_shared<HealAbility>());
        } else {
          enemy.addAbility(std::make_shared<TeleportAbility>());
        }
        data.enemies.push_back(std::move(enemy));
      } else if (tile == 'F') {
        RobotFactory factory(pos, 15);
        for (const Position& occ : factory.getOccupiedPositions()) {
          if (data.grid.isValidPosition(occ)) {
            data.grid.getCell(occ).setWalkable(false);
          }
        }
        data.factories.push_back(factory);
      }
    }
  }

  return data;
}