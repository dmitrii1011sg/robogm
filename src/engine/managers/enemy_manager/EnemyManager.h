#ifndef ROBOGM_ENEMYMANAGER_H
#define ROBOGM_ENEMYMANAGER_H

#include <algorithm>
#include <vector>

#include "core/entities/robot/Robot.h"
#include "engine/entity_controllers/enemy_controller/EnemyController.h"
#include "engine/managers/IEntityManager.h"

class EnemyManager : public IEntityManager {
 private:
  std::vector<Robot> entities_;
  EnemyController controller_;

 public:
  explicit EnemyManager(std::vector<Robot> entities = {})
      : entities_(std::move(entities)) {}
  ~EnemyManager() override = default;

  EnemyManager(EnemyManager&&)  = default;
  EnemyManager& operator=(EnemyManager&&)  = default;

  void updateTurn(World& world) override;
  void cleanUp() override;

  void addEntity(Robot robot) { entities_.push_back(std::move(robot)); }
  const std::vector<Robot>& getEntities() const { return entities_; }
  std::vector<Robot>& getEntities() { return entities_; }

  bool isEmpty() const { return entities_.empty(); }

  Robot* getEnemyAt(Position pos);
  const Robot* getEnemyAt(Position pos) const;
};

#endif  // ROBOGM_ENEMYMANAGER_H
