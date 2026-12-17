#ifndef ROBOGM_ROBOTFACTORY_H
#define ROBOGM_ROBOTFACTORY_H

#include <vector>

#include "core/geometry/Position.h"

class RobotFactory {
 private:
  Position topLeftPos_;
  int spawnInterval_;
  int turnsSpawn_;

 public:
  static constexpr int WIDTH = 2;
  static constexpr int HEIGHT = 2;

  RobotFactory(Position topLeftPos, int spawnInterval);

  Position getTopLeftPosition() const { return topLeftPos_; }
  int getSpawnInterval() const { return spawnInterval_; }
  int getTurnsUntilSpawn() const { return turnsSpawn_; }
  void setTurnsUntilSpawn(int turns);

  std::vector<Position> getOccupiedPositions() const;
  bool occupiesPosition(Position pos) const;
  std::vector<Position> getAdjacentPositions() const;

  bool tick();
};

#endif  // ROBOGM_ROBOTFACTORY_H