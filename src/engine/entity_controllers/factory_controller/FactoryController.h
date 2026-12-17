#ifndef ROBOGM_FACTORYCONTROLLER_H
#define ROBOGM_FACTORYCONTROLLER_H

#include <random>
#include <vector>

#include "core/entities/robot_factory/RobotFactory.h"
#include "engine/entity_controllers/IEntityController.h"

class World;

class FactoryController : public IEntityController {
 private:
  static constexpr int SPAWN_HP = 40;
  static constexpr int SPAWN_ATTACK = 4;
  static constexpr int SPAWN_ENERGY = 20;

  std::mt19937 rng_{std::random_device{}()};

 public:
  FactoryController() = default;
  ~FactoryController() override = default;

  void process(std::vector<RobotFactory>& factories, World& world);
};

#endif  // ROBOGM_FACTORYCONTROLLER_H