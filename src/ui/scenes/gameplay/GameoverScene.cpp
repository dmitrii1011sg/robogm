#include "GameoverScene.h"

#include <utility>

#include "ui/components/label/Label.h"
#include "ui/scenes/menus/MainMenuScene.h"

GameoverScene::GameoverScene(IRenderer& renderer, std::string result)
    : renderer_(renderer), result_(std::move(result)) {}

void GameoverScene::init() {
  auto content = std::make_shared<Container>(LayoutDirection::Vertical);
  content->addChild(std::make_shared<Label>(result_), 1);
  content->addChild(std::make_shared<Label>("ENTER: Main Menu | Q: Quit"), 1);

  buildCenteredPanel(std::move(content), " GAME OVER ", 44, 6);
}

void GameoverScene::update(GameCommand cmd, SceneManager& manager) {
  if (cmd == GameCommand::Select) {
    manager.clearAndPush(std::make_unique<MainMenuScene>(renderer_));
  } else if (cmd == GameCommand::Quit) {
    manager.quit();
  }
}