#include "Inventory.h"

#include <cstddef>
#include <memory>

#include "core/entities/robot/Robot.h"
#include "core/statuses/attack_boost_status/AttackBoostStatus.h"

void Inventory::addItem(Item item) { items_.push_back(item); }

bool Inventory::useItem(int index, Robot& target) {
  if (!target.isAlive() || index < 0 ||
      static_cast<std::size_t>(index) >= items_.size()) {
    return false;
  }

  const Item item = items_[index];
  switch (item.type) {
    case ItemType::HealthPotion:
      target.heal(item.value);
      break;
    case ItemType::EnergyPotion:
      target.getStats().restoreEnergy(item.value);
      break;
    case ItemType::AttackBoost:
      target.addStatus(std::make_shared<AttackBoostStatus>(3, item.value));
      break;
  }

  items_.erase(items_.begin() + index);
  return true;
}
