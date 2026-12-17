#include "SceneManager.h"

void SceneManager::pushScene(std::unique_ptr<IScene> scene) {
  if (!scene) {
    throw std::invalid_argument("Scene cannot be null");
  }

  scene->init();
  scenes.push(std::move(scene));
}

void SceneManager::popScene() {
  if (!scenes.empty()) {
    scenes.pop();
  }
  if (!scenes.empty()) {
    scenes.top()->onResume();
  }
}

void SceneManager::replaceScene(std::unique_ptr<IScene> scene) {
  if (!scene) {
    throw std::invalid_argument("Scene cannot be null");
  }

  scene->init();
  if (!scenes.empty()) {
    scenes.pop();
  }
  scenes.push(std::move(scene));
}

void SceneManager::clearAndPush(std::unique_ptr<IScene> scene) {
  if (!scene) {
    throw std::invalid_argument("Scene cannot be null");
  }

  scene->init();
  while (!scenes.empty()) {
    scenes.pop();
  }
  scenes.push(std::move(scene));
}

void SceneManager::update(GameCommand cmd) {
  if (!scenes.empty()) {
    scenes.top()->update(cmd, *this);
  }
}

void SceneManager::draw(IRenderer& renderer) const {
  if (!scenes.empty()) {
    scenes.top()->draw(renderer);
  }
}
