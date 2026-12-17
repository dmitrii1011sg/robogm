#ifndef ROBOGM_MAINMENUSCENE_H
#define ROBOGM_MAINMENUSCENE_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "ui/components/label/Label.h"
#include "ui/renderer/IRenderer.h"
#include "ui/scenes/BaseMenuScene.h"
#include "ui/scenes/SceneManager.h"

class MainMenuScene : public BaseMenuScene {
 public:
  explicit MainMenuScene(IRenderer& renderer, std::string initialMessage = "");

  void init() override;
  void update(GameCommand cmd, SceneManager& manager) override;

 private:
  IRenderer& renderer_;
  std::string initialMessage_;
  std::size_t selectedIndex_ = 0;
  std::vector<std::string> items_;

  std::vector<std::shared_ptr<Label>> itemLabels_;
  std::shared_ptr<Label> statusLabel_;

  void updateLabels();
  void handleSelect(SceneManager& manager);
};

#endif  // ROBOGM_MAINMENUSCENE_H