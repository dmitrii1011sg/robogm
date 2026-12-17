#include "Panel.h"

#include "ui/renderer/cli/CliRenderer.h"

Panel::Panel(std::shared_ptr<IUIElement> content, std::string title)
    : content_(std::move(content)), title_(std::move(title)) {}

void Panel::draw(IRenderer& renderer, int x, int y, int width,
                 int height) const {
  if (width < 2 || height < 2) {
    return;
  }

  std::string topBorder = "┌";

  if (!title_.empty() && title_.size() <= width - 4) {
    topBorder += "─" + title_;
    int remaining = width - 3 - title_.size();
    for (int i = 0; i < remaining; ++i) {
      topBorder += "─";
    }
  } else {
    for (int i = 0; i < width - 2; ++i) {
      topBorder += "─";
    }
  }
  topBorder += "┐";
  renderer.drawString(x, y, topBorder);

  for (int i = 1; i < height - 1; ++i) {
    renderer.drawString(x, y + i, "│");
    renderer.drawString(x + width - 1, y + i, "│");
  }

  std::string bottomBorder = "╘";
  for (int i = 0; i < width - 2; ++i) {
    bottomBorder += "═";
  }
  bottomBorder += "╛";
  renderer.drawString(x, y + height - 1, bottomBorder);

  if (content_) {
    content_->draw(renderer, x + 1, y + 1, width - 2, height - 2);
  }
}
