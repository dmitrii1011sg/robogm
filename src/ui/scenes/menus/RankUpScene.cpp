#include "RankUpScene.h"

#include "core/abilities/area_strike/AreaStrikeAbility.h"
#include "core/abilities/heal/HealAbility.h"
#include "core/abilities/ranged_strike/RangedStrikeAbility.h"
#include "core/abilities/teleport/TeleportAbility.h"

RankUpScene::RankUpScene(Robot& player, bool blockUpgrades)
    : player_(player), blockUpgrades_(blockUpgrades) {}

void RankUpScene::buildOptions() {
  options_.clear();

  if (!blockUpgrades_) {
    for (auto& ability : player_.getAbilitiesMut()) {
      options_.push_back({"[UPGRADE] " + ability->getName(),
                          ability->getDescription(),
                          [ability]() { ability->upgrade(); }});
    }
  }

  const std::vector<std::shared_ptr<IAbility>> allPool = {
      std::make_shared<AreaStrikeAbility>(),
      std::make_shared<RangedStrikeAbility>(), std::make_shared<HealAbility>(),
      std::make_shared<TeleportAbility>()};

  for (const auto& candidate : allPool) {
    if (!player_.hasAbility(candidate->getId())) {
      options_.push_back(
          {"[UNLOCK]  " + candidate->getName(), candidate->getDescription(),
           [this, candidate]() { player_.addAbility(candidate); }});
    }
  }
}

void RankUpScene::init() {
  buildOptions();

  auto container = std::make_shared<Container>(LayoutDirection::Vertical);
  auto header = std::make_shared<Label>(
      "RANK UP! Current Rank: " + std::to_string(player_.getStats().getRank()) +
      " | Choose ability unlock or upgrade:");
  container->addChild(header, 2);

  optionLabels_.clear();
  for (std::size_t i = 0; i < options_.size(); ++i) {
    auto lbl = std::make_shared<Label>("");
    optionLabels_.push_back(lbl);
    container->addChild(lbl, 1);
  }

  descLabel_ = std::make_shared<Label>("");
  container->addChild(descLabel_, 2);
  container->addChild(
      std::make_shared<Label>("W/S: Select | ENTER: Apply Upgrade"), 1);

  updateLabels();
  buildCenteredPanel(std::move(container), " RANK UP REWARD ", 72,
                     static_cast<int>(options_.size()) + 8);
}

void RankUpScene::updateLabels() {
  if (options_.empty()) return;

  for (std::size_t i = 0; i < options_.size(); ++i) {
    const std::string prefix = (i == selectedIndex_) ? " > " : "   ";
    optionLabels_[i]->setText(prefix + options_[i].title);
  }
  descLabel_->setText("Details: " + options_[selectedIndex_].description);
}

void RankUpScene::update(GameCommand cmd, SceneManager& manager) {
  if (options_.empty()) {
    player_.consumePendingRankUp();
    manager.popScene();
    return;
  }

  switch (cmd) {
    case GameCommand::MoveUp:
      selectedIndex_ = wrapIndex(selectedIndex_, -1, options_.size());
      updateLabels();
      break;
    case GameCommand::MoveDown:
      selectedIndex_ = wrapIndex(selectedIndex_, 1, options_.size());
      updateLabels();
      break;
    case GameCommand::Select:
      options_[selectedIndex_].apply();
      player_.consumePendingRankUp();
      manager.popScene();
      break;
    default:
      break;
  }
}