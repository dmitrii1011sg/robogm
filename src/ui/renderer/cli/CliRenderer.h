#ifndef ROBOGM_CLIRENDERER_H
#define ROBOGM_CLIRENDERER_H

#include <iostream>
#include <vector>

#include "ui/renderer/IRenderer.h"

#ifdef _WIN32
#include <windows.h>
#endif

struct RenderCell {
  std::string ch = " ";
  Color fg = Color::White();
  Color bg = Color::Black();
};

class CliRenderer : public IRenderer {
 private:
  int width_, height_;
  std::vector<RenderCell> buffer_;

  Color currentFg_ = Color::White();
  Color currentBg_ = Color::Black();

 public:
  CliRenderer(int w, int h);
  ~CliRenderer() override;

  void setColor(Color foreground, Color background = Color::Black()) override;
  void resetColor() override;

  void clear() override;
  void drawString(int x, int y, const std::string& text) override;
  void present() override;

  void resize(int width, int height) override;
  int getWidth() const override { return width_; }
  int getHeight() const override { return height_; }
};

#endif  // ROBOGM_CLIRENDERER_H
