#ifndef ROBOGM_MAPGENERATOR_H
#define ROBOGM_MAPGENERATOR_H

#include <random>
#include <vector>

#include "core/entities/robot/Robot.h"
#include "core/entities/robot_factory/RobotFactory.h"
#include "core/game/difficulty/Difficulty.h"
#include "core/map/grid/Grid.h"

struct MapData {
  Grid grid;
  Position playerSpawn{1, 1};
  std::vector<RobotFactory> factories;
  std::vector<Robot> enemies;

  MapData(int width, int height) : grid(width, height) {}
};

class MapGenerator {
 private:
  static constexpr int SAFE_ZONE_RADIUS = 3;
  static constexpr int PLAYER_SPAWN_X = 1;
  static constexpr int PLAYER_SPAWN_Y = 1;
  static constexpr int WALL_SEGMENT_MIN_LENGTH = 3;
  static constexpr int WALL_SEGMENT_MAX_LENGTH = 6;
  static constexpr int CELLS_PER_WALL = 35;
  static constexpr int CELLS_PER_FACTORY = 200;
  static constexpr int MAX_PLACEMENT_ATTEMPTS = 50;
  static constexpr int MIN_FACTORY_SPACING = 4;
  static constexpr int FACTORY_SPAWN_INTERVAL = 15;

  std::mt19937 randomEngine_;

  void setupBorders(MapData& mapData);
  void generateWallSegments(MapData& mapData, int numSegments);
  void setMovementCosts(MapData& mapData);
  void placeCellStatuses(MapData& mapData, int levelIndex);
  void placeFactories(MapData& mapData, int numFactories);
  void spawnEnemies(MapData& mapData, int levelIndex, Difficulty difficulty);

  std::shared_ptr<IStatus> createRandomStatus();
  bool isInSafeZone(Position pos) const;
  bool canPlaceFactoryAt(const MapData& mapData, Position pos) const;

 public:
  explicit MapGenerator(unsigned int seed = std::random_device{}());

  MapData generate(int width, int height, int levelIndex = 1,
                   Difficulty difficulty = Difficulty::Easy);
};

#endif  // ROBOGM_MAPGENERATOR_H
