#include "ItemGrantStatus.h"

#include "core/entities/robot/Robot.h"
#include "core/inventory/Inventory.h"

ItemGrantStatus::ItemGrantStatus(Item item) : item_(item) {}

std::string ItemGrantStatus::getId() const { return "item_grant"; }

std::string ItemGrantStatus::getName() const { return "BountyItem"; }

bool ItemGrantStatus::isExpired() const { return expired_; }

void ItemGrantStatus::attachTo(Robot& target) {
  if (target.getTeam() == Team::PLAYER) {
    if (auto inv = target.getInventory()) {
      inv->addItem(item_);
    }
  }
  expired_ = true;
}

bool ItemGrantStatus::tryMergeWith(IStatus& /*incoming*/) { return false; }