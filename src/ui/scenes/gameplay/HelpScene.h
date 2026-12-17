#ifndef ROBOGM_HELPSCENE_H
#define ROBOGM_HELPSCENE_H

#include "ui/scenes/BaseMenuScene.h"
#include "ui/scenes/SceneManager.h"

class HelpScene : public BaseMenuScene {
 public:
  void init() override;
  void update(GameCommand cmd, SceneManager& manager) override;
};

#endif  // ROBOGM_HELPSCENE_H