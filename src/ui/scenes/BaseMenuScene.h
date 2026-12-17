#ifndef ROBOGM_BASEMENUSCENE_H
#define ROBOGM_BASEMENUSCENE_H

#include <cstddef>
#include <memory>
#include <string>

#include "ui/components/base/IUIElement.h"
#include "ui/components/container/Container.h"
#include "ui/scenes/IScene.h"

class BaseMenuScene : public IScene {
 protected:
  std::shared_ptr<Container> rootLayout_;

  void buildCenteredPanel(std::shared_ptr<IUIElement> content,
                          const std::string& title, int panelWidth,
                          int panelHeight);

  static std::size_t wrapIndex(std::size_t current, int delta,
                               std::size_t count);

 public:
  void draw(IRenderer& renderer) const override;
};

#endif  // ROBOGM_BASEMENUSCENE_H