#ifndef ROBOGM_ABILITYMENUSCENE_H
#define ROBOGM_ABILITYMENUSCENE_H

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

#include "core/entities/robot/Robot.h"
#include "ui/components/label/Label.h"
#include "ui/scenes/BaseMenuScene.h"
#include "ui/scenes/SceneManager.h"

class AbilityMenuScene : public BaseMenuScene {
 public:
  AbilityMenuScene(Robot& player,
                   std::function<void(std::size_t)> onSelectAbility);

  void init() override;
  void update(GameCommand cmd, SceneManager& manager) override;

 private:
  Robot& player_;
  std::function<void(std::size_t)> onSelectAbility_;
  std::size_t selectedIndex_ = 0;

  std::vector<std::shared_ptr<Label>> optionLabels_;
  std::shared_ptr<Label> descLabel_;

  void updateLabels();
};

#endif  // ROBOGM_ABILITYMENUSCENE_H