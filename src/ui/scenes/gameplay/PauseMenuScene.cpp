#include "PauseMenuScene.h"

#include "core/config/AppPaths.h"
#include "core/serialization/save/GameSaveManager.h"
#include "ui/scenes/gameplay/MainScene.h"
#include "ui/scenes/menus/MainMenuScene.h"

PauseMenuScene::PauseMenuScene(IRenderer& renderer, IGame& currentGame,
                               bool useCustomTheme)
    : renderer_(renderer),
      currentGame_(currentGame),
      useCustomTheme_(useCustomTheme),
      options_{"Resume Game", "Save Game", "Load Game", "Exit to Main Menu"} {}

void PauseMenuScene::init() {
  auto container = std::make_shared<Container>(LayoutDirection::Vertical);

  optionLabels_.clear();
  for (std::size_t i = 0; i < options_.size(); ++i) {
    auto lbl = std::make_shared<Label>("");
    optionLabels_.push_back(lbl);
    container->addChild(lbl, 1);
  }

  statusLabel_ = std::make_shared<Label>("");
  container->addChild(statusLabel_, 2);
  container->addChild(
      std::make_shared<Label>("W/S: Navigate | ENTER: Select | ESC: Back"), 1);

  updateLabels();
  buildCenteredPanel(std::move(container), " PAUSE MENU ", 60, 11);
}

void PauseMenuScene::updateLabels() {
  for (std::size_t i = 0; i < options_.size(); ++i) {
    const std::string prefix = (i == selectedIndex_) ? " > " : "   ";
    optionLabels_[i]->setText(prefix + options_[i]);
  }
}

void PauseMenuScene::update(GameCommand cmd, SceneManager& manager) {
  switch (cmd) {
    case GameCommand::MoveUp:
      statusLabel_->setText("");
      selectedIndex_ = wrapIndex(selectedIndex_, -1, options_.size());
      updateLabels();
      break;
    case GameCommand::MoveDown:
      statusLabel_->setText("");
      selectedIndex_ = wrapIndex(selectedIndex_, 1, options_.size());
      updateLabels();
      break;
    case GameCommand::Select:
      if (selectedIndex_ == 0) {
        manager.popScene();
      } else if (selectedIndex_ == 1) {
        manager.emitLog(LogCategory::AppInfo, "Attempting to save game...");
        GameSaveManager saveManager;
        const SaveOperationResult res = saveManager.saveGame(
            currentGame_, std::string(AppPaths::SAVE_FILE), useCustomTheme_);
        statusLabel_->setText(res.message);
        manager.emitLog(
            res.success ? LogCategory::AppInfo : LogCategory::AppError,
            res.message);
      } else if (selectedIndex_ == 2) {
        manager.emitLog(LogCategory::AppInfo, "Attempting to load game...");
        GameSaveManager saveManager;
        SaveOperationResult res =
            saveManager.loadGame(std::string(AppPaths::SAVE_FILE));
        if (!res.success) {
          statusLabel_->setText(res.message);
          manager.emitLog(LogCategory::AppError, res.message);
        } else {
          manager.emitLog(LogCategory::AppInfo, res.message);
          manager.clearAndPush(std::make_unique<MainScene>(
              renderer_, std::move(res.loadedGame), res.useCustomTheme));
        }
      } else if (selectedIndex_ == 3) {
        manager.emitLog(LogCategory::AppInfo, "Exited to main menu");
        manager.clearAndPush(std::make_unique<MainMenuScene>(renderer_));
      }
      break;
    case GameCommand::Back:
    case GameCommand::Quit:
      manager.popScene();
      break;
    default:
      break;
  }
}