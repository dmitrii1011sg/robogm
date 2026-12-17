#include "InventoryScene.h"

InventoryScene::InventoryScene(Inventory& inventory, Robot& player)
    : inventory_(inventory), player_(player) {}

void InventoryScene::init() {
  auto container = std::make_shared<Container>(LayoutDirection::Vertical);

  listLabel_ = std::make_shared<Label>("");
  container->addChild(listLabel_, 8);
  container->addChild(
      std::make_shared<Label>("W/S: Select Item | ENTER: Use | ESC/I: Close"),
      1);

  updateListText();
  buildCenteredPanel(std::move(container), " PLAYER INVENTORY ", 60, 12);
}

void InventoryScene::updateListText() {
  const auto& items = inventory_.getItems();
  if (items.empty()) {
    listLabel_->setText(
        "Inventory is empty.\nStep on status cells to find items!");
    return;
  }

  if (selectedIndex_ >= items.size()) {
    selectedIndex_ = items.size() - 1;
  }

  std::string text;
  for (std::size_t i = 0; i < items.size(); ++i) {
    text += (i == selectedIndex_) ? " > " : "   ";
    text += items[i].getName() + "\n";
  }
  listLabel_->setText(text);
}

void InventoryScene::update(GameCommand cmd, SceneManager& manager) {
  const auto& items = inventory_.getItems();

  switch (cmd) {
    case GameCommand::MoveUp:
      if (!items.empty()) {
        selectedIndex_ = wrapIndex(selectedIndex_, -1, items.size());
        updateListText();
      }
      break;
    case GameCommand::MoveDown:
      if (!items.empty()) {
        selectedIndex_ = wrapIndex(selectedIndex_, 1, items.size());
        updateListText();
      }
      break;
    case GameCommand::Select:
      if (!items.empty()) {
        inventory_.useItem(static_cast<int>(selectedIndex_), player_);
        updateListText();
      }
      break;
    case GameCommand::Back:
    case GameCommand::OpenInventory:
      manager.popScene();
      break;
    default:
      break;
  }
}