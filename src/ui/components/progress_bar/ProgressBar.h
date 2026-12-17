#ifndef ROBOGM_PROGRESSBAR_H
#define ROBOGM_PROGRESSBAR_H

#include <string>

#include "ui/components/base/IUIElement.h"

class ProgressBar : public IUIElement {
 private:
  std::string label_;
  int current_;
  int max_;
  Color fillColor_;
  Color emptyColor_;
  bool showValue_;
  int labelWidth_;

  std::string buildPrefix() const;
  std::string buildValue() const;
  void drawBar(IRenderer& renderer, int x, int y, int width) const;

 public:
  ProgressBar(std::string label, int current, int max,
              Color fillColor = Color::Green(),
              Color emptyColor = Color::DarkGray(), bool showValue = true,
              int labelWidth = 5);

  void setValue(int current, int max);
  void setLabel(const std::string& label) { label_ = label; }

  void draw(IRenderer& renderer, int x, int y, int width,
            int height) const override;
};

#endif  // ROBOGM_PROGRESSBAR_H
