#include <string>

#include "core/config/AppPaths.h"
#include "core/logging/GameLogger.h"
#include "input/cli/CliInputController.h"
#include "input/command_registry/CommandRegistry.h"
#include "ui/renderer/cli/CliRenderer.h"
#include "ui/scenes/SceneManager.h"
#include "ui/scenes/menus/MainMenuScene.h"

int main() {
  GameLogger<true> logger(LogCategory::All);

  SceneManager sceneManager;

  ScopedConnection logConn = logger.observe(sceneManager.onLogEvent());
  ScopedConnection filterConn =
      sceneManager.onLogFilterChangedEvent().subscribe(
          [&logger](LogCategory mask) { logger.setFilterMask(mask); });

  sceneManager.emitLog(LogCategory::AppInfo, "Application started");

  CliRenderer renderer(90, 25);
  CommandRegistry commandRegistry;
  const ControlLoadResult ctrlStatus =
      commandRegistry.loadFromToml(std::string(AppPaths::CONTROLS_FILE));
  if (!ctrlStatus.success) {
    sceneManager.emitLog(LogCategory::AppError, ctrlStatus.message);
  }

  CliInputController input(commandRegistry);

  sceneManager.pushScene(std::make_unique<MainMenuScene>(
      renderer, ctrlStatus.success ? "" : ctrlStatus.message));

  while (sceneManager.isRunning()) {
    renderer.clear();
    sceneManager.draw(renderer);
    renderer.present();

    const GameCommand cmd = input.getCommand();
    sceneManager.update(cmd);
  }

  sceneManager.emitLog(LogCategory::AppInfo, "Application closed");

  return 0;
}