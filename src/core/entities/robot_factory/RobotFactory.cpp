#include "RobotFactory.h"

#include <stdexcept>

RobotFactory::RobotFactory(Position topLeftPos, int spawnInterval)
    : topLeftPos_(topLeftPos),
      spawnInterval_(spawnInterval),
      turnsSpawn_(spawnInterval) {
  if (spawnInterval <= 0) {
    throw std::invalid_argument("spawnInterval must be > 0");
  }
}

void RobotFactory::setTurnsUntilSpawn(int turns) {
  if (turns <= 0 || turns > spawnInterval_) {
    throw std::invalid_argument("turnsUntilSpawn out of valid range");
  }
  turnsSpawn_ = turns;
}

std::vector<Position> RobotFactory::getOccupiedPositions() const {
  std::vector<Position> occupied;
  occupied.reserve(WIDTH * HEIGHT);

  for (int dx = 0; dx < WIDTH; ++dx) {
    for (int dy = 0; dy < HEIGHT; ++dy) {
      occupied.push_back(topLeftPos_.translated(dx, dy));
    }
  }

  return occupied;
}

bool RobotFactory::occupiesPosition(Position pos) const {
  const int left = topLeftPos_.getX();
  const int top = topLeftPos_.getY();
  return pos.getX() >= left && pos.getX() < left + WIDTH && pos.getY() >= top &&
         pos.getY() < top + HEIGHT;
}

std::vector<Position> RobotFactory::getAdjacentPositions() const {
  std::vector<Position> adjacent;
  adjacent.reserve((WIDTH + 2) * (HEIGHT + 2) - WIDTH * HEIGHT);

  for (int dx = -1; dx <= WIDTH; ++dx) {
    for (int dy = -1; dy <= HEIGHT; ++dy) {
      if (dx >= 0 && dx < WIDTH && dy >= 0 && dy < HEIGHT) {
        continue;
      }
      adjacent.push_back(topLeftPos_.translated(dx, dy));
    }
  }

  return adjacent;
}

bool RobotFactory::tick() {
  --turnsSpawn_;
  if (turnsSpawn_ <= 0) {
    turnsSpawn_ = spawnInterval_;
    return true;
  }
  return false;
}