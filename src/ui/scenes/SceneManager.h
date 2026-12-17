#ifndef ROBOGM_SCENEMANAGER_H
#define ROBOGM_SCENEMANAGER_H

#include <memory>
#include <stack>

#include "core/events/Event.h"
#include "core/logging/LogCategory.h"
#include "ui/scenes/IScene.h"

class SceneManager {
 private:
  std::stack<std::unique_ptr<IScene>> scenes;
  bool shouldQuit = false;
  Event<LogCategory, const std::string&> appLogEvent_;
  Event<LogCategory> onLogFilterChangedEvent_;
  LogCategory currentLogMask_ = LogCategory::All;

 public:
  void pushScene(std::unique_ptr<IScene> scene);
  void popScene();
  void replaceScene(std::unique_ptr<IScene> scene);
  void clearAndPush(std::unique_ptr<IScene> scene);

  void quit() { shouldQuit = true; }
  bool isRunning() const { return !scenes.empty() && !shouldQuit; }

  void update(GameCommand cmd);
  void draw(IRenderer& renderer) const;

  const Event<LogCategory, const std::string&>& onLogEvent() const {
    return appLogEvent_;
  }
  void emitLog(LogCategory cat, const std::string& msg) const {
    appLogEvent_.notify(cat, msg);
  }

  void setLogMask(LogCategory mask) {
    currentLogMask_ = mask;
    onLogFilterChangedEvent_.notify(mask);
  }
  LogCategory getLogMask() const { return currentLogMask_; }
  const Event<LogCategory>& onLogFilterChangedEvent() const {
    return onLogFilterChangedEvent_;
  }
};

#endif  // ROBOGM_SCENEMANAGER_H