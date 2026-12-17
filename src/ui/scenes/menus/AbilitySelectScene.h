#ifndef ROBOGM_ABILITYSELECTSCENE_H
#define ROBOGM_ABILITYSELECTSCENE_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "core/abilities/IAbility.h"
#include "core/config/AppPaths.h"
#include "core/game/base/IGame.h"
#include "core/game/base/LevelMode.h"
#include "core/game/difficulty/Difficulty.h"
#include "ui/components/label/Label.h"
#include "ui/renderer/IRenderer.h"
#include "ui/scenes/BaseMenuScene.h"
#include "ui/scenes/SceneManager.h"

class AbilitySelectScene : public BaseMenuScene {
 public:
  AbilitySelectScene(
      IRenderer& renderer, int mapWidth, int mapHeight,
      LevelMode levelMode = LevelMode::RandomFinite,
      Difficulty difficulty = Difficulty::Easy, bool useCustomTheme = false,
      std::string levelsFilePath = std::string(AppPaths::LEVELS_FILE));

  void init() override;
  void update(GameCommand cmd, SceneManager& manager) override;

 private:
  IRenderer& renderer_;
  int mapWidth_;
  int mapHeight_;
  LevelMode levelMode_;
  Difficulty difficulty_;
  bool useCustomTheme_;
  std::string levelsFilePath_;
  std::size_t selectedIndex_ = 0;

  std::vector<std::shared_ptr<IAbility>> choices_;
  std::vector<std::shared_ptr<Label>> optionLabels_;
  std::shared_ptr<Label> descLabel_;
  std::shared_ptr<Label> errorLabel_;

  void updateLabels();
  std::unique_ptr<IGame> createGameInstance() const;
};

#endif  // ROBOGM_ABILITYSELECTSCENE_H