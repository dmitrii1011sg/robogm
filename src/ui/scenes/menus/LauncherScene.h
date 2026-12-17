#ifndef ROBOGM_LAUNCHERSCENE_H
#define ROBOGM_LAUNCHERSCENE_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "core/game/base/LevelMode.h"
#include "core/game/difficulty/Difficulty.h"
#include "core/logging/LogCategory.h"
#include "ui/components/label/Label.h"
#include "ui/renderer/IRenderer.h"
#include "ui/scenes/BaseMenuScene.h"
#include "ui/scenes/SceneManager.h"

class LauncherScene : public BaseMenuScene {
 public:
  enum class MenuItem {
    Resolution = 0,
    MapSize,
    LevelModeItem,
    DifficultyItem,
    VisualTheme,
    LogAppInfo,
    LogGameInfo,
    LogAppError,
    LogGameError,
    StartGame,
    QuitGame,
    Count,
  };

  explicit LauncherScene(IRenderer& renderer,
                         LogCategory initialLogMask = LogCategory::All);

  void init() override;
  void update(GameCommand cmd, SceneManager& manager) override;

 private:
  struct ResolutionOption {
    std::string name;
    int width;
    int height;
  };

  struct MapSizeOption {
    std::string name;
    int width;
    int height;
  };

  struct LevelModeOption {
    std::string name;
    LevelMode mode;
  };

  struct DifficultyOption {
    std::string name;
    Difficulty diff;
  };

  struct VisualThemeOption {
    std::string name;
    bool customFromFile;
  };

  IRenderer& renderer_;
  LogCategory logMask_;
  MenuItem currentSelection_ = MenuItem::StartGame;

  std::vector<ResolutionOption> resolutions_;
  std::size_t selectedResolution_ = 0;

  std::vector<MapSizeOption> mapSizes_;
  std::size_t selectedMapSize_ = 1;

  std::vector<LevelModeOption> levelModes_;
  std::size_t selectedLevelMode_ = 0;

  std::vector<DifficultyOption> difficulties_;
  std::size_t selectedDifficulty_ = 0;

  std::vector<VisualThemeOption> visualThemes_;
  std::size_t selectedVisualTheme_ = 0;

  std::shared_ptr<Label> resolutionLabel_;
  std::shared_ptr<Label> mapSizeLabel_;
  std::shared_ptr<Label> levelModeLabel_;
  std::shared_ptr<Label> difficultyLabel_;
  std::shared_ptr<Label> visualThemeLabel_;
  std::shared_ptr<Label> logAppInfoLabel_;
  std::shared_ptr<Label> logGameInfoLabel_;
  std::shared_ptr<Label> logAppErrorLabel_;
  std::shared_ptr<Label> logGameErrorLabel_;
  std::shared_ptr<Label> startLabel_;
  std::shared_ptr<Label> quitLabel_;
  std::shared_ptr<Label> errorLabel_;

  void updateLabels();
  void handleSelectionChange(int delta);
  void handleOptionChange(int delta, SceneManager& manager);
  void toggleLogFlag(LogCategory flag, SceneManager& manager);
  void startGame(SceneManager& manager);
};

#endif  // ROBOGM_LAUNCHERSCENE_H