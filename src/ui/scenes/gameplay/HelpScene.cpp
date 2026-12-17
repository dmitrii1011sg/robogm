#include "HelpScene.h"

#include "ui/components/label/Label.h"

void HelpScene::init() {
  auto container = std::make_shared<Container>(LayoutDirection::Vertical);

  const std::string helpText =
      "=== CONTROLS ===\n"
      "WASD        : Move player / attack adjacent enemy\n"
      "ENTER       : End current turn (restores energy & MP)\n"
      "E           : Open abilities menu\n"
      "I           : Open inventory\n"
      "H           : Open / Close this help screen\n"
      "ESC         : Cancel action / Close popup menu\n"
      "Q           : Quit game\n\n"
      "=== MAP LENSES ===\n"
      "0 : Standard view\n"
      "1 : Highlight movement cost per cell\n"
      "2 : Highlight enemies\n"
      "3 : Highlight walls / Impassable terrain\n"
      "4 : Highlight cells with statuses\n\n"
      "=== ABILITIES & TARGETING ===\n"
      "When using Ranged strike or Teleport, use WASD\n"
      "to move cursor [] within range, then press ENTER.";

  container->addChild(std::make_shared<Label>(helpText), 16);
  container->addChild(
      std::make_shared<Label>("Press H, ESC, or ENTER to return"), 1);

  buildCenteredPanel(std::move(container), " GAME GUIDE & CONTROLS ", 70, 20);
}

void HelpScene::update(GameCommand cmd, SceneManager& manager) {
  if (cmd == GameCommand::OpenHelp || cmd == GameCommand::Back ||
      cmd == GameCommand::Select) {
    manager.popScene();
  }
}