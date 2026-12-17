#include "MapGenerator.h"

#include <algorithm>
#include <cstdlib>

#include "core/abilities/heal/HealAbility.h"
#include "core/abilities/teleport/TeleportAbility.h"
#include "core/statuses/burn_status/BurnStatus.h"
#include "core/statuses/item_grant_status/ItemGrantStatus.h"
#include "core/statuses/overload_status/OverloadStatus.h"
#include "core/statuses/shield_status/ShieldStatus.h"
#include "core/statuses/slow_status/SlowStatus.h"

MapGenerator::MapGenerator(unsigned int seed) : randomEngine_(seed) {}

MapData MapGenerator::generate(int width, int height, int levelIndex,
                               Difficulty difficulty) {
  MapData mapData(width, height);
  mapData.playerSpawn = Position(PLAYER_SPAWN_X, PLAYER_SPAWN_Y);

  setupBorders(mapData);

  const int wallCount = (width * height) / CELLS_PER_WALL;
  generateWallSegments(mapData, wallCount);

  setMovementCosts(mapData);
  placeCellStatuses(mapData, levelIndex);

  const int factoryCount = std::max(1, (width * height) / CELLS_PER_FACTORY);
  placeFactories(mapData, factoryCount);

  spawnEnemies(mapData, levelIndex, difficulty);

  return mapData;
}

std::shared_ptr<IStatus> MapGenerator::createRandomStatus() {
  std::uniform_int_distribution<int> dist(0, 4);
  switch (dist(randomEngine_)) {
    case 0:
      return std::make_shared<SlowStatus>(1);
    case 1:
      return std::make_shared<OverloadStatus>();
    case 2:
      return std::make_shared<BurnStatus>(3, 5);
    case 3:
      return std::make_shared<ShieldStatus>(15);
    case 4: {
      std::uniform_int_distribution<int> itemDist(0, 2);
      const int itemRoll = itemDist(randomEngine_);
      if (itemRoll == 0) {
        return std::make_shared<ItemGrantStatus>(
            Item{ItemType::HealthPotion, 30});
      }
      if (itemRoll == 1) {
        return std::make_shared<ItemGrantStatus>(
            Item{ItemType::EnergyPotion, 25});
      }
      return std::make_shared<ItemGrantStatus>(Item{ItemType::AttackBoost, 8});
    }
    default:
      return nullptr;
  }
}

void MapGenerator::placeCellStatuses(MapData& mapData, int levelIndex) {
  const int bonus = std::min(30, std::max(0, levelIndex - 1) * 4);
  const double emptyWeight = std::max(45, 85 - bonus);
  const double oneStatusWeight = 12 + (bonus * 2) / 3;
  const double twoStatusesWeight = 3 + bonus / 3;

  std::discrete_distribution<int> statusCountDist(
      {emptyWeight, oneStatusWeight, twoStatusesWeight});

  const int width = mapData.grid.getWidth();
  const int height = mapData.grid.getHeight();

  for (int y = 1; y < height - 1; ++y) {
    for (int x = 1; x < width - 1; ++x) {
      const Position pos(x, y);
      if (isInSafeZone(pos)) continue;

      Cell& cell = mapData.grid.getCell(pos);
      if (!cell.isWalkable()) continue;

      const int count = statusCountDist(randomEngine_);
      for (int i = 0; i < count; ++i) {
        cell.addStatus(createRandomStatus());
      }
    }
  }
}

void MapGenerator::setupBorders(MapData& mapData) {
  const int width = mapData.grid.getWidth();
  const int height = mapData.grid.getHeight();

  for (int x = 0; x < width; ++x) {
    mapData.grid.getCell({x, 0}).setWalkable(false);
    mapData.grid.getCell({x, height - 1}).setWalkable(false);
  }

  for (int y = 1; y < height - 1; ++y) {
    mapData.grid.getCell({0, y}).setWalkable(false);
    mapData.grid.getCell({width - 1, y}).setWalkable(false);
  }
}

void MapGenerator::generateWallSegments(MapData& mapData, int numSegments) {
  const int width = mapData.grid.getWidth();
  const int height = mapData.grid.getHeight();

  if (width < 6 || height < 6) return;

  std::uniform_int_distribution<int> dirDist(0, 1);
  std::uniform_int_distribution<int> lenDist(WALL_SEGMENT_MIN_LENGTH,
                                             WALL_SEGMENT_MAX_LENGTH);
  std::uniform_int_distribution<int> xDist(2, width - 3);
  std::uniform_int_distribution<int> yDist(2, height - 3);

  for (int i = 0; i < numSegments; ++i) {
    const int startX = xDist(randomEngine_);
    const int startY = yDist(randomEngine_);
    const int length = lenDist(randomEngine_);
    const bool isHorizontal = dirDist(randomEngine_) == 0;

    for (int step = 0; step < length; ++step) {
      const int x = startX + (isHorizontal ? step : 0);
      const int y = startY + (isHorizontal ? 0 : step);

      if (x < 1 || x >= width - 1 || y < 1 || y >= height - 1) break;
      if (isInSafeZone({x, y})) continue;

      mapData.grid.getCell({x, y}).setWalkable(false);
    }
  }
}

void MapGenerator::setMovementCosts(MapData& mapData) {
  std::discrete_distribution<int> costDist({70, 20, 10});

  const int width = mapData.grid.getWidth();
  const int height = mapData.grid.getHeight();

  for (int y = 1; y < height - 1; ++y) {
    for (int x = 1; x < width - 1; ++x) {
      if (isInSafeZone({x, y})) continue;

      Cell& cell = mapData.grid.getCell({x, y});
      if (cell.isWalkable()) {
        cell.setMovementCost(costDist(randomEngine_) + 1);
      }
    }
  }
}

void MapGenerator::placeFactories(MapData& mapData, int numFactories) {
  const int width = mapData.grid.getWidth();
  const int height = mapData.grid.getHeight();

  if (width < 8 || height < 8) return;

  std::uniform_int_distribution<int> xDist(3, width - 5);
  std::uniform_int_distribution<int> yDist(3, height - 5);

  int attempts = 0;
  while (static_cast<int>(mapData.factories.size()) < numFactories &&
         attempts++ < MAX_PLACEMENT_ATTEMPTS) {
    const Position pos(xDist(randomEngine_), yDist(randomEngine_));

    if (!canPlaceFactoryAt(mapData, pos)) continue;

    RobotFactory factory(pos, FACTORY_SPAWN_INTERVAL);
    mapData.factories.push_back(factory);

    for (const Position& p : factory.getOccupiedPositions()) {
      mapData.grid.getCell(p).setWalkable(false);
    }

    for (const Position& p : factory.getAdjacentPositions()) {
      if (mapData.grid.isValidPosition(p)) {
        mapData.grid.getCell(p).setWalkable(true);
      }
    }
  }
}

void MapGenerator::spawnEnemies(MapData& mapData, int levelIndex,
                                Difficulty difficulty) {
  std::uniform_int_distribution<int> abilityDist(0, 1);
  const int extraRank = (difficulty == Difficulty::Normal) ? 1
                        : (difficulty == Difficulty::Hard) ? 2
                                                           : 0;
  const int enemyRank = std::max(1, levelIndex + extraRank);

  for (const RobotFactory& factory : mapData.factories) {
    for (const Position& pos : factory.getAdjacentPositions()) {
      if (!mapData.grid.isValidPosition(pos) ||
          !mapData.grid.getCell(pos).isWalkable()) {
        continue;
      }

      Robot enemy(pos, Stats(40, 4, 20), Team::ENEMY);
      enemy.promoteToRank(enemyRank);
      if (abilityDist(randomEngine_) == 0) {
        enemy.addAbility(std::make_shared<HealAbility>());
      } else {
        enemy.addAbility(std::make_shared<TeleportAbility>());
      }

      mapData.enemies.push_back(std::move(enemy));
      break;
    }
  }
}

bool MapGenerator::isInSafeZone(Position pos) const {
  return std::abs(pos.getX() - PLAYER_SPAWN_X) <= SAFE_ZONE_RADIUS &&
         std::abs(pos.getY() - PLAYER_SPAWN_Y) <= SAFE_ZONE_RADIUS;
}

bool MapGenerator::canPlaceFactoryAt(const MapData& mapData,
                                     Position pos) const {
  if (isInSafeZone(pos)) return false;

  for (const RobotFactory& factory : mapData.factories) {
    const Position topLeft = factory.getTopLeftPosition();
    if (std::abs(topLeft.getX() - pos.getX()) < MIN_FACTORY_SPACING &&
        std::abs(topLeft.getY() - pos.getY()) < MIN_FACTORY_SPACING) {
      return false;
    }
  }

  return true;
}
