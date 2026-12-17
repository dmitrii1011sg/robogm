#include "Container.h"

Container::Container(LayoutDirection dir) : direction(dir) {}

void Container::addChild(std::shared_ptr<IUIElement> child, const int size) {
  children.push_back({std::move(child), size});
}

void Container::draw(IRenderer& renderer, const int x, const int y,
                     const int width, const int height) const {
  if (children.empty() || width <= 0 || height <= 0) {
    return;
  }

  int flexCount = 0;
  int occupiedSpace = 0;

  for (const ChildNode& child : children) {
    if (child.fixedSize > 0)
      occupiedSpace += child.fixedSize;
    else
      flexCount++;
  }

  const int totalSpace =
      (direction == LayoutDirection::Horizontal) ? width : height;
  const int flexSize =
      flexCount > 0 ? std::max(0, (totalSpace - occupiedSpace) / flexCount) : 0;

  int currentX = x;
  int currentY = y;

  for (const auto& [el, fixedSize] : children) {
    int childWidth = width;
    int childHeight = height;

    if (direction == LayoutDirection::Horizontal)
      childWidth = (fixedSize > 0) ? fixedSize : flexSize;
    else
      childHeight = (fixedSize > 0) ? fixedSize : flexSize;

    el->draw(renderer, currentX, currentY, childWidth, childHeight);

    if (direction == LayoutDirection::Horizontal)
      currentX += childWidth;
    else
      currentY += childHeight;
  }
}
