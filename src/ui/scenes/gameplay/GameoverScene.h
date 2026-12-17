#ifndef ROBOGM_GAMEOVERSCENE_H
#define ROBOGM_GAMEOVERSCENE_H

#include <string>

#include "ui/renderer/IRenderer.h"
#include "ui/scenes/BaseMenuScene.h"
#include "ui/scenes/SceneManager.h"

class GameoverScene : public BaseMenuScene {
 public:
  GameoverScene(IRenderer& renderer, std::string result);

  void init() override;
  void update(GameCommand cmd, SceneManager& manager) override;

 private:
  IRenderer& renderer_;
  std::string result_;
};

#endif  // ROBOGM_GAMEOVERSCENE_H