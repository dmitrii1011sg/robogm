#ifndef ROBOGM_RANKUPSCENE_H
#define ROBOGM_RANKUPSCENE_H

#include <cstddef>
#include <memory>
#include <vector>

#include "core/entities/robot/Robot.h"
#include "ui/components/label/Label.h"
#include "ui/scenes/BaseMenuScene.h"
#include "ui/scenes/SceneManager.h"

struct RankUpOption {
  std::string title;
  std::string description;
  std::function<void()> apply;
};

class RankUpScene : public BaseMenuScene {
 public:
  explicit RankUpScene(Robot& player, bool blockUpgrades = false);

  void init() override;
  void update(GameCommand cmd, SceneManager& manager) override;

 private:
  Robot& player_;
  std::size_t selectedIndex_ = 0;
  bool blockUpgrades_ = false;

  std::vector<RankUpOption> options_;
  std::vector<std::shared_ptr<Label>> optionLabels_;
  std::shared_ptr<Label> descLabel_;

  void buildOptions();
  void updateLabels();
};

#endif  // ROBOGM_RANKUPSCENE_H
