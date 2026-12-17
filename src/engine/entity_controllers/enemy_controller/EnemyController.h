#ifndef ROBOGM_ENEMYCONTROLLER_H
#define ROBOGM_ENEMYCONTROLLER_H

#include <vector>

#include "core/entities/robot/Robot.h"
#include "engine/entity_controllers/IEntityController.h"

class World;

class EnemyController : public IEntityController {
 private:
  static constexpr int ATTACK_ENERGY_COST = 20;
  static constexpr int MOVE_ENERGY_MULTIPLIER = 10;

  void processEnemy(Robot& enemy, World& world, Robot& player,
                    const std::vector<Robot>& enemies);

  void tryAttackPlayer(Robot& enemy, Robot& player);
  bool tryMoveTowards(Robot& enemy, World& world, Position targetPos,
                      const Robot& player, const std::vector<Robot>& enemies);

  bool tryStepTo(Robot& enemy, Position pos, World& world, const Robot& player,
                 const std::vector<Robot>& enemies);

  bool isOccupied(Position pos, const Robot& player,
                  const std::vector<Robot>& enemies) const;
  bool isAdjacent(Position a, Position b) const;

 public:
  EnemyController() = default;
  ~EnemyController() override = default;

  bool process(std::vector<Robot>& enemies, Robot& player, World& world);
};

#endif  // ROBOGM_ENEMYCONTROLLER_H