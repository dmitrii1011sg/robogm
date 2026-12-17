#ifndef ROBOGM_ISCENE_H
#define ROBOGM_ISCENE_H

#include "input/GameCommand.h"
#include "ui/renderer/IRenderer.h"

class SceneManager;

class IScene {
 public:
  virtual ~IScene() = default;
  virtual void init() = 0;
  virtual void onResume() {}

  virtual void update(GameCommand cmd, SceneManager& manager) = 0;
  virtual void draw(IRenderer& renderer) const = 0;
};

#endif  // ROBOGM_ISCENE_H
