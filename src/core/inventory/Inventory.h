#ifndef ROBOGM_INVENTORY_H
#define ROBOGM_INVENTORY_H
#include <string>
#include <vector>

#include "core/inventory/item/Item.h"

class Robot;

class Inventory {
 private:
  std::vector<Item> items_;

 public:
  void addItem(Item item);
  bool useItem(int index, Robot& target);
  const std::vector<Item>& getItems() const { return items_; }
};

#endif  // ROBOGM_INVENTORY_H
