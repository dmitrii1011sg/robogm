#ifndef ROBOGM_IRENDERER_H
#define ROBOGM_IRENDERER_H

#include <string>

#include "ui/renderer/Color.h"

class IRenderer {
 public:
  virtual ~IRenderer() = default;

  virtual void setColor(Color foreground,
                        Color background = Color::Black()) = 0;
  virtual void resetColor() = 0;

  virtual void clear() = 0;
  virtual void drawString(int x, int y, const std::string& text) = 0;
  virtual void present() = 0;

  virtual void resize(int width, int height) = 0;
  virtual int getWidth() const = 0;
  virtual int getHeight() const = 0;
};

#endif  // ROBOGM_IRENDERER_H
