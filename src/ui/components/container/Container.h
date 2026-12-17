#ifndef ROBOGM_CONTAINER_H
#define ROBOGM_CONTAINER_H

#include <memory>
#include <vector>

#include "ui/components/base/IUIElement.h"
#include "ui/components/container/LayoutDirection.h"

struct ChildNode {
  std::shared_ptr<IUIElement> element;
  int fixedSize;
};

class Container : public IUIElement {
 private:
  LayoutDirection direction;
  std::vector<ChildNode> children;

 public:
  explicit Container(LayoutDirection dir);

  void addChild(std::shared_ptr<IUIElement> child, int size);

  void draw(IRenderer& renderer, int x, int y, int width,
            int height) const override;
};

#endif  // ROBOGM_CONTAINER_H
