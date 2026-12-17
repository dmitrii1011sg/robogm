#include "LauncherScene.h"

#include <cstdint>
#include <exception>
#include <utility>

#include "core/config/AppPaths.h"
#include "ui/scenes/menus/AbilitySelectScene.h"

LauncherScene::LauncherScene(IRenderer& renderer, LogCategory initialLogMask)
    : renderer_(renderer), logMask_(initialLogMask) {}

void LauncherScene::init() {
  resolutions_ = {{"90 x 25 (Default)", 90, 25},
                  {"100 x 30 (Medium)", 100, 30},
                  {"120 x 35 (Large)", 120, 35}};

  mapSizes_ = {{"Small (15x15)", 15, 15},
               {"Medium (25x25)", 25, 25},
               {"Large (40x40)", 40, 40}};

  levelModes_ = {{"Random (3 Levels)", LevelMode::RandomFinite},
                 {"Endless", LevelMode::Endless},
                 {"Fixed (levels.txt)", LevelMode::FixedFile}};

  difficulties_ = {{"Easy (No Modifiers)", Difficulty::Easy},
                   {"Normal (+1 Modifier)", Difficulty::Normal},
                   {"Hard (+2 Modifiers)", Difficulty::Hard}};

  visualThemes_ = {{"Standard", false}, {"Custom (theme.toml)", true}};

  resolutionLabel_ = std::make_shared<Label>("");
  mapSizeLabel_ = std::make_shared<Label>("");
  levelModeLabel_ = std::make_shared<Label>("");
  difficultyLabel_ = std::make_shared<Label>("");
  visualThemeLabel_ = std::make_shared<Label>("");
  logAppInfoLabel_ = std::make_shared<Label>("");
  logGameInfoLabel_ = std::make_shared<Label>("");
  logAppErrorLabel_ = std::make_shared<Label>("");
  logGameErrorLabel_ = std::make_shared<Label>("");
  startLabel_ = std::make_shared<Label>("");
  quitLabel_ = std::make_shared<Label>("");
  errorLabel_ = std::make_shared<Label>("");

  updateLabels();

  auto menuContainer = std::make_shared<Container>(LayoutDirection::Vertical);
  menuContainer->addChild(resolutionLabel_, 1);
  menuContainer->addChild(mapSizeLabel_, 1);
  menuContainer->addChild(levelModeLabel_, 1);
  menuContainer->addChild(difficultyLabel_, 1);
  menuContainer->addChild(visualThemeLabel_, 1);
  menuContainer->addChild(logAppInfoLabel_, 1);
  menuContainer->addChild(logGameInfoLabel_, 1);
  menuContainer->addChild(logAppErrorLabel_, 1);
  menuContainer->addChild(logGameErrorLabel_, 1);
  menuContainer->addChild(startLabel_, 1);
  menuContainer->addChild(quitLabel_, 2);
  menuContainer->addChild(errorLabel_, 1);
  menuContainer->addChild(
      std::make_shared<Label>(
          "   WASD: Navigate & Change Options\n   ENTER: Select | ESC: Back"),
      0);

  buildCenteredPanel(std::move(menuContainer), " ROBOGM LAUNCHER ", 68, 17);
}

void LauncherScene::update(GameCommand cmd, SceneManager& manager) {
  switch (cmd) {
    case GameCommand::MoveUp:
      handleSelectionChange(-1);
      break;
    case GameCommand::MoveDown:
      handleSelectionChange(1);
      break;
    case GameCommand::MoveLeft:
      handleOptionChange(-1, manager);
      break;
    case GameCommand::MoveRight:
      handleOptionChange(1, manager);
      break;
    case GameCommand::Select:
      if (currentSelection_ == MenuItem::StartGame) {
        startGame(manager);
      } else if (currentSelection_ == MenuItem::QuitGame) {
        manager.popScene();
      } else {
        handleOptionChange(1, manager);
      }
      break;
    case GameCommand::Back:
      manager.popScene();
      break;
    case GameCommand::Quit:
      manager.quit();
      break;
    default:
      break;
  }
}

void LauncherScene::handleSelectionChange(int delta) {
  const std::size_t next =
      wrapIndex(static_cast<std::size_t>(currentSelection_), delta,
                static_cast<std::size_t>(MenuItem::Count));
  currentSelection_ = static_cast<MenuItem>(next);
  updateLabels();
}

void LauncherScene::toggleLogFlag(LogCategory flag, SceneManager& manager) {
  const uint8_t rawMask = static_cast<uint8_t>(logMask_);
  const uint8_t rawFlag = static_cast<uint8_t>(flag);
  logMask_ = static_cast<LogCategory>(rawMask ^ rawFlag);
  manager.setLogMask(logMask_);
}

void LauncherScene::handleOptionChange(int delta, SceneManager& manager) {
  errorLabel_->setText("");
  switch (currentSelection_) {
    case MenuItem::Resolution: {
      selectedResolution_ =
          wrapIndex(selectedResolution_, delta, resolutions_.size());
      const auto& res = resolutions_[selectedResolution_];
      renderer_.resize(res.width, res.height);
      break;
    }
    case MenuItem::MapSize:
      selectedMapSize_ = wrapIndex(selectedMapSize_, delta, mapSizes_.size());
      break;
    case MenuItem::LevelModeItem:
      selectedLevelMode_ =
          wrapIndex(selectedLevelMode_, delta, levelModes_.size());
      break;
    case MenuItem::DifficultyItem:
      selectedDifficulty_ =
          wrapIndex(selectedDifficulty_, delta, difficulties_.size());
      break;
    case MenuItem::VisualTheme:
      selectedVisualTheme_ =
          wrapIndex(selectedVisualTheme_, delta, visualThemes_.size());
      break;
    case MenuItem::LogAppInfo:
      toggleLogFlag(LogCategory::AppInfo, manager);
      break;
    case MenuItem::LogGameInfo:
      toggleLogFlag(LogCategory::GameInfo, manager);
      break;
    case MenuItem::LogAppError:
      toggleLogFlag(LogCategory::AppError, manager);
      break;
    case MenuItem::LogGameError:
      toggleLogFlag(LogCategory::GameError, manager);
      break;
    default:
      break;
  }
  updateLabels();
}

void LauncherScene::updateLabels() {
  auto prefix = [this](MenuItem item) -> std::string {
    return currentSelection_ == item ? " > " : "   ";
  };
  auto flagState = [this](LogCategory flag) -> std::string {
    return hasLogCategory(logMask_, flag) ? "ON" : "OFF";
  };

  resolutionLabel_->setText(prefix(MenuItem::Resolution) + "Resolution:    < " +
                            resolutions_[selectedResolution_].name + " >");

  if (levelModes_[selectedLevelMode_].mode == LevelMode::FixedFile) {
    mapSizeLabel_->setText(prefix(MenuItem::MapSize) +
                           "Map Size:      [ From levels.txt ]");
  } else {
    mapSizeLabel_->setText(prefix(MenuItem::MapSize) + "Map Size:      < " +
                           mapSizes_[selectedMapSize_].name + " >");
  }

  levelModeLabel_->setText(prefix(MenuItem::LevelModeItem) +
                           "Level Mode:    < " +
                           levelModes_[selectedLevelMode_].name + " >");

  difficultyLabel_->setText(prefix(MenuItem::DifficultyItem) +
                            "Difficulty:    < " +
                            difficulties_[selectedDifficulty_].name + " >");

  visualThemeLabel_->setText(prefix(MenuItem::VisualTheme) +
                             "Visuals:       < " +
                             visualThemes_[selectedVisualTheme_].name + " >");

  logAppInfoLabel_->setText(prefix(MenuItem::LogAppInfo) + "Log AppInfo:   < " +
                            flagState(LogCategory::AppInfo) + " >");

  logGameInfoLabel_->setText(prefix(MenuItem::LogGameInfo) +
                             "Log GameInfo:  < " +
                             flagState(LogCategory::GameInfo) + " >");

  logAppErrorLabel_->setText(prefix(MenuItem::LogAppError) +
                             "Log AppError:  < " +
                             flagState(LogCategory::AppError) + " >");

  logGameErrorLabel_->setText(prefix(MenuItem::LogGameError) +
                              "Log GameError: < " +
                              flagState(LogCategory::GameError) + " >");

  startLabel_->setText(prefix(MenuItem::StartGame) + "[ START GAME ]");
  quitLabel_->setText(prefix(MenuItem::QuitGame) + "[ BACK TO MENU ]");
}

void LauncherScene::startGame(SceneManager& manager) {
  const auto& res = resolutions_[selectedResolution_];
  renderer_.resize(res.width, res.height);

  const auto& map = mapSizes_[selectedMapSize_];
  const LevelMode mode = levelModes_[selectedLevelMode_].mode;

  manager.pushScene(std::make_unique<AbilitySelectScene>(
      renderer_, map.width, map.height, mode,
      difficulties_[selectedDifficulty_].diff,
      visualThemes_[selectedVisualTheme_].customFromFile,
      std::string(AppPaths::LEVELS_FILE)));
}