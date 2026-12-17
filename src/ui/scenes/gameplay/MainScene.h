#ifndef ROBOGM_MAINSCENE_H
#define ROBOGM_MAINSCENE_H

#include <cstddef>
#include <memory>

#include "core/game/base/IGame.h"
#include "engine/World.h"
#include "ui/components/container/Container.h"
#include "ui/components/label/Label.h"
#include "ui/components/map/IMapView.h"
#include "ui/components/progress_bar/ProgressBar.h"
#include "ui/renderer/IRenderer.h"
#include "ui/scenes/IScene.h"

class MainScene : public IScene {
 public:
  MainScene(IRenderer& renderer, std::unique_ptr<IGame> game,
            bool useCustomTheme = false);

  void init() override;
  void onResume() override;
  void update(GameCommand cmd, SceneManager& manager) override;
  void draw(IRenderer& renderer) const override;

 private:
  IRenderer& renderer_;
  std::unique_ptr<IGame> game_;
  bool useCustomTheme_ = false;
  std::shared_ptr<Container> rootLayout_;

  bool targetingMode_ = false;
  std::size_t activeAbilityIndex_ = 0;
  Position targetCursor_{1, 1};

  std::shared_ptr<IMapView> mapView_;

  std::shared_ptr<ProgressBar> targetHpBar_;
  std::shared_ptr<Label> targetInfoLabel_;

  std::shared_ptr<Label> turnLabel_;
  std::shared_ptr<ProgressBar> hpBar_;
  std::shared_ptr<ProgressBar> energyBar_;
  std::shared_ptr<ProgressBar> mpBar_;
  std::shared_ptr<ProgressBar> expBar_;
  std::shared_ptr<Label> playerStatusLabel_;

  std::shared_ptr<Label> wrapLabel_;

  ScopedConnection gameLogConn_;

  void handleCommand(GameCommand cmd, SceneManager& manager);
  void handleTargetingCommand(GameCommand cmd);
  void activateOrTargetAbility(std::size_t abilityIndex);
  bool handleMapLens(GameCommand cmd);
  void updateUiState();
  void checkGameOver(SceneManager& manager);
  void updatePlayerStatsUi();
  void updateControlsHintUi();
  void updateTargetPanelUi();
};

#endif  // ROBOGM_MAINSCENE_H