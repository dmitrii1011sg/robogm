#ifndef ROBOGM_INVENTORYSCENE_H
#define ROBOGM_INVENTORYSCENE_H

#include <cstddef>
#include <memory>

#include "core/entities/robot/Robot.h"
#include "core/inventory/Inventory.h"
#include "ui/components/label/Label.h"
#include "ui/scenes/BaseMenuScene.h"
#include "ui/scenes/SceneManager.h"

class InventoryScene : public BaseMenuScene {
 public:
  InventoryScene(Inventory& inventory, Robot& player);

  void init() override;
  void update(GameCommand cmd, SceneManager& manager) override;

 private:
  Inventory& inventory_;
  Robot& player_;
  std::size_t selectedIndex_ = 0;
  std::shared_ptr<Label> listLabel_;

  void updateListText();
};

#endif  // ROBOGM_INVENTORYSCENE_H