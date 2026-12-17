#ifndef ROBOGM_IUIELEMENT_H
#define ROBOGM_IUIELEMENT_H

#include "ui/renderer/IRenderer.h"

class IUIElement {
 public:
  virtual ~IUIElement() = default;

  virtual void draw(IRenderer& renderer, int x, int y, int width,
                    int height) const = 0;
};

#endif  // ROBOGM_IUIELEMENT_H
