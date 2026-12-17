#ifndef ROBOGM_PLAYERMANAGER_H
#define ROBOGM_PLAYERMANAGER_H

#include <cstddef>
#include <memory>
#include <utility>

#include "core/inventory/Inventory.h"
#include "engine/entity_controllers/player_controller/PlayerController.h"
#include "engine/managers/IEntityManager.h"

class PlayerManager : public IEntityManager {
 private:
  Robot player_;
  PlayerController controller_;

 public:
  explicit PlayerManager(Robot player) : player_(std::move(player)) {
    if (!player_.getInventory()) {
      player_.setInventory(std::make_shared<Inventory>());
    }
  }
  ~PlayerManager() override = default;

  PlayerManager(PlayerManager&&) = default;
  PlayerManager& operator=(PlayerManager&&) = default;

  bool handleCommand(GameCommand cmd, World& world) {
    return controller_.processCommand(cmd, player_, world);
  }

  bool castAbility(std::size_t abilityIdx, World& world, Position targetPos) {
    return controller_.castAbility(player_, abilityIdx, world, targetPos);
  }

  void updateTurn(World& /*world*/) override { player_.onTurnEnd(); }
  void cleanUp() override {}

  Robot& getPlayer() { return player_; }
  const Robot& getPlayer() const { return player_; }

  Inventory& getInventory() { return *player_.getInventory(); }
  const Inventory& getInventory() const { return *player_.getInventory(); }
};

#endif  // ROBOGM_PLAYERMANAGER_H