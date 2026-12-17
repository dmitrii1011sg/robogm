#include "BaseMenuScene.h"

#include "ui/components/panel/Panel.h"

void BaseMenuScene::draw(IRenderer& renderer) const {
  if (rootLayout_) {
    rootLayout_->draw(renderer, 0, 0, renderer.getWidth(),
                      renderer.getHeight());
  }
}

void BaseMenuScene::buildCenteredPanel(std::shared_ptr<IUIElement> content,
                                       const std::string& title, int panelWidth,
                                       int panelHeight) {
  auto panel = std::make_shared<Panel>(std::move(content), title);

  auto middleRow = std::make_shared<Container>(LayoutDirection::Horizontal);
  middleRow->addChild(std::make_shared<Container>(LayoutDirection::Horizontal),
                      0);
  middleRow->addChild(panel, panelWidth);
  middleRow->addChild(std::make_shared<Container>(LayoutDirection::Horizontal),
                      0);

  rootLayout_ = std::make_shared<Container>(LayoutDirection::Vertical);
  rootLayout_->addChild(std::make_shared<Container>(LayoutDirection::Vertical),
                        0);
  rootLayout_->addChild(middleRow, panelHeight);
  rootLayout_->addChild(std::make_shared<Container>(LayoutDirection::Vertical),
                        0);
}

std::size_t BaseMenuScene::wrapIndex(std::size_t current, int delta,
                                     std::size_t count) {
  if (count == 0) return 0;
  const int step = delta % static_cast<int>(count);
  const int next =
      (static_cast<int>(current) + step + static_cast<int>(count)) %
      static_cast<int>(count);
  return static_cast<std::size_t>(next);
}