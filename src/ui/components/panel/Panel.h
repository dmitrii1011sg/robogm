#ifndef ROBOGM_PANEL_H
#define ROBOGM_PANEL_H

#include <memory>

#include "ui/components/base/IUIElement.h"
#include "ui/renderer/IRenderer.h"

class Panel : public IUIElement {
 private:
  std::shared_ptr<IUIElement> content_;
  std::string title_;

 public:
  explicit Panel(std::shared_ptr<IUIElement> content = nullptr,
                 std::string title = "");

  void draw(IRenderer& renderer, int x, int y, int width,
            int height) const override;
};

#endif  // ROBOGM_PANEL_H
