#ifndef ROBOGM_ITEM_H
#define ROBOGM_ITEM_H

#include <stdexcept>
#include <string>

enum class ItemType { HealthPotion, EnergyPotion, AttackBoost };

struct Item {
  ItemType type;
  int value;

  Item(ItemType itemType, int itemValue) : type(itemType), value(itemValue) {
    if (itemValue <= 0) {
      throw std::invalid_argument("Item value must be > 0");
    }
  }

  std::string getName() const {
    switch (type) {
      case ItemType::HealthPotion:
        return "Healing Salve (+" + std::to_string(value) + " HP)";
      case ItemType::EnergyPotion:
        return "Clarity Potion (+" + std::to_string(value) + " EN)";
      case ItemType::AttackBoost:
        return "Double Damage Rune (+" + std::to_string(value) + " ATK, 3t)";
    }
    return "Unknown Item";
  }
};

#endif  // ROBOGM_ITEM_H
