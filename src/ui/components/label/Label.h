#ifndef ROBOGM_LABEL_H
#define ROBOGM_LABEL_H

#include "ui/components/base/IUIElement.h"

class Label : public IUIElement {
 private:
  std::string text_;

 public:
  explicit Label(std::string t);

  void setText(const std::string& t) { text_ = t; }

  void draw(IRenderer& renderer, int x, int y, int width,
            int height) const override;
};

#endif  // ROBOGM_LABEL_H
