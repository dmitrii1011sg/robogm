#ifndef ROBOGM_FACTORYMANAGER_H
#define ROBOGM_FACTORYMANAGER_H

#include <utility>
#include <vector>

#include "core/entities/robot_factory/RobotFactory.h"
#include "engine/entity_controllers/factory_controller/FactoryController.h"
#include "engine/managers/IEntityManager.h"

class FactoryManager : public IEntityManager {
 private:
  std::vector<RobotFactory> entities_;
  FactoryController controller_;

 public:
  explicit FactoryManager(std::vector<RobotFactory> entities = {})
      : entities_(std::move(entities)) {}
  ~FactoryManager() override = default;

  FactoryManager(FactoryManager&&) = default;
  FactoryManager& operator=(FactoryManager&&) = default;

  void updateTurn(World& world) override;
  void cleanUp() override {}

  void addEntity(const RobotFactory& factory) { entities_.push_back(factory); }
  const std::vector<RobotFactory>& getEntities() const { return entities_; }
  std::vector<RobotFactory>& getEntitiesMut() { return entities_; }

  bool isFactoryAt(Position pos) const;
};

#endif  // ROBOGM_FACTORYMANAGER_H