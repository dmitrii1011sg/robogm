#include "MainMenuScene.h"

#include <utility>

#include "core/config/AppPaths.h"
#include "core/serialization/save/GameSaveManager.h"
#include "ui/scenes/gameplay/MainScene.h"
#include "ui/scenes/menus/LauncherScene.h"

MainMenuScene::MainMenuScene(IRenderer& renderer, std::string initialMessage)
    : renderer_(renderer),
      initialMessage_(std::move(initialMessage)),
      items_{"[ NEW GAME ]", "[ LOAD GAME ]", "[ QUIT ]"} {}

void MainMenuScene::init() {
  auto menuContainer = std::make_shared<Container>(LayoutDirection::Vertical);

  itemLabels_.clear();
  for (std::size_t i = 0; i < items_.size(); ++i) {
    auto lbl = std::make_shared<Label>("");
    itemLabels_.push_back(lbl);
    menuContainer->addChild(lbl, 1);
  }

  statusLabel_ = std::make_shared<Label>(
      initialMessage_.empty() ? "" : "   " + initialMessage_);
  menuContainer->addChild(statusLabel_, 2);
  menuContainer->addChild(
      std::make_shared<Label>("   W/S: Navigate | ENTER: Select | Q: Quit"), 1);

  updateLabels();
  buildCenteredPanel(std::move(menuContainer), " ROBOGM MAIN MENU ", 66, 11);
}

void MainMenuScene::updateLabels() {
  for (std::size_t i = 0; i < items_.size(); ++i) {
    const std::string prefix = (i == selectedIndex_) ? " > " : "   ";
    itemLabels_[i]->setText(prefix + items_[i]);
  }
}

void MainMenuScene::handleSelect(SceneManager& manager) {
  if (selectedIndex_ == 0) {
    manager.pushScene(
        std::make_unique<LauncherScene>(renderer_, manager.getLogMask()));
  } else if (selectedIndex_ == 1) {
    manager.emitLog(LogCategory::AppInfo,
                    "Attempting to load game from main menu...");
    GameSaveManager saveManager;
    SaveOperationResult res =
        saveManager.loadGame(std::string(AppPaths::SAVE_FILE));
    if (!res.success) {
      statusLabel_->setText("   " + res.message);
      manager.emitLog(LogCategory::AppError, res.message);
      return;
    }
    manager.emitLog(LogCategory::AppInfo, res.message);
    manager.clearAndPush(std::make_unique<MainScene>(
        renderer_, std::move(res.loadedGame), res.useCustomTheme));
  } else if (selectedIndex_ == 2) {
    manager.quit();
  }
}

void MainMenuScene::update(GameCommand cmd, SceneManager& manager) {
  switch (cmd) {
    case GameCommand::MoveUp:
      statusLabel_->setText("");
      selectedIndex_ = wrapIndex(selectedIndex_, -1, items_.size());
      updateLabels();
      break;
    case GameCommand::MoveDown:
      statusLabel_->setText("");
      selectedIndex_ = wrapIndex(selectedIndex_, 1, items_.size());
      updateLabels();
      break;
    case GameCommand::Select:
      handleSelect(manager);
      break;
    case GameCommand::Quit:
      manager.quit();
      break;
    default:
      break;
  }
}