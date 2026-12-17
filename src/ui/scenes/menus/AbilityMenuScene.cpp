#include "AbilityMenuScene.h"

#include <utility>

AbilityMenuScene::AbilityMenuScene(
    Robot& player, std::function<void(std::size_t)> onSelectAbility)
    : player_(player), onSelectAbility_(std::move(onSelectAbility)) {}

void AbilityMenuScene::init() {
  auto container = std::make_shared<Container>(LayoutDirection::Vertical);

  const auto& abilities = player_.getAbilities();
  optionLabels_.clear();

  for (std::size_t i = 0; i < abilities.size(); ++i) {
    auto lbl = std::make_shared<Label>("");
    optionLabels_.push_back(lbl);
    container->addChild(lbl, 1);
  }

  descLabel_ = std::make_shared<Label>("");
  container->addChild(descLabel_, 2);
  container->addChild(
      std::make_shared<Label>("W/S: Navigate | ENTER: Cast | ESC/E: Back"), 1);

  updateLabels();
  buildCenteredPanel(std::move(container), " ABILITIES ", 68,
                     static_cast<int>(abilities.size()) + 6);
}

void AbilityMenuScene::updateLabels() {
  const auto& abilities = player_.getAbilities();
  if (abilities.empty()) {
    descLabel_->setText("No abilities learned.");
    return;
  }

  const int currentEnergy = player_.getStats().getEnergy();

  for (std::size_t i = 0; i < abilities.size(); ++i) {
    const std::string prefix = (i == selectedIndex_) ? " > " : "   ";
    const int cost = abilities[i]->getEnergyCost();
    const std::string costStatus =
        (currentEnergy >= cost) ? "" : " [NO ENERGY]";

    optionLabels_[i]->setText(prefix + abilities[i]->getName() + " (" +
                              std::to_string(cost) + " EN)" + costStatus);
  }

  const auto& current = abilities[selectedIndex_];
  if (currentEnergy < current->getEnergyCost()) {
    descLabel_->setText("Requires " + std::to_string(current->getEnergyCost()) +
                        " EN (Current: " + std::to_string(currentEnergy) +
                        "). Cannot cast.");
  } else {
    descLabel_->setText(current->getDescription());
  }
}

void AbilityMenuScene::update(GameCommand cmd, SceneManager& manager) {
  const auto& abilities = player_.getAbilities();

  switch (cmd) {
    case GameCommand::MoveUp:
      if (!abilities.empty()) {
        selectedIndex_ = wrapIndex(selectedIndex_, -1, abilities.size());
        updateLabels();
      }
      break;
    case GameCommand::MoveDown:
      if (!abilities.empty()) {
        selectedIndex_ = wrapIndex(selectedIndex_, 1, abilities.size());
        updateLabels();
      }
      break;
    case GameCommand::Select:
      if (!abilities.empty() &&
          player_.getStats().getEnergy() >=
              abilities[selectedIndex_]->getEnergyCost()) {
        const std::size_t chosen = selectedIndex_;
        auto callback = onSelectAbility_;
        manager.popScene();
        callback(chosen);
      }
      break;
    case GameCommand::Back:
    case GameCommand::OpenAbilities:
      manager.popScene();
      break;
    default:
      break;
  }
}