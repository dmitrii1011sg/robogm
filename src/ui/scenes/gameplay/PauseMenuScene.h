#ifndef ROBOGM_PAUSEMENUSCENE_H
#define ROBOGM_PAUSEMENUSCENE_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "core/game/base/IGame.h"
#include "ui/components/label/Label.h"
#include "ui/renderer/IRenderer.h"
#include "ui/scenes/BaseMenuScene.h"
#include "ui/scenes/SceneManager.h"

class PauseMenuScene : public BaseMenuScene {
 public:
  PauseMenuScene(IRenderer& renderer, IGame& currentGame,
                 bool useCustomTheme = false);

  void init() override;
  void update(GameCommand cmd, SceneManager& manager) override;

 private:
  IRenderer& renderer_;
  IGame& currentGame_;
  bool useCustomTheme_ = false;
  std::size_t selectedIndex_ = 0;
  std::vector<std::string> options_;

  std::vector<std::shared_ptr<Label>> optionLabels_;
  std::shared_ptr<Label> statusLabel_;

  void updateLabels();
};

#endif  // ROBOGM_PAUSEMENUSCENE_H