#ifndef ROBOGM_PLAYERCONTROLLER_H
#define ROBOGM_PLAYERCONTROLLER_H

#include <cstddef>

#include "core/entities/robot/Robot.h"
#include "engine/entity_controllers/IEntityController.h"
#include "input/GameCommand.h"

class World;

class PlayerController : public IEntityController {
 private:
  static constexpr int BASE_ATTACK_ENERGY = 20;
  static constexpr int MOVE_ENERGY_MULTIPLIER = 10;

  bool tryMoveOrAttack(int dx, int dy, Robot& player, World& world);

 public:
  bool processCommand(GameCommand cmd, Robot& player, World& world);
  bool castAbility(Robot& player, std::size_t abilityIndex, World& world,
                   Position targetPos);
};

#endif  // ROBOGM_PLAYERCONTROLLER_H