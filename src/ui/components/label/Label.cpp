#include "Label.h"

#include <utility>

Label::Label(std::string t) : text_(std::move(t)) {}

void Label::draw(IRenderer& renderer, int x, int y, int width,
                 int height) const {
  if (width <= 0 || height <= 0) {
    return;
  }

  std::size_t pos = 0;
  int row = 0;

  while (pos <= text_.size() && row < height) {
    std::size_t end = text_.find('\n', pos);

    if (end == std::string::npos) {
      end = text_.size();
    }

    std::string_view paragraph(text_.data() + pos, end - pos);
    pos = end + 1;

    std::size_t offset = 0;
    while (offset < paragraph.size() && row < height) {
      std::size_t take =
          std::min<std::size_t>(width, paragraph.size() - offset);
      std::string line(paragraph.substr(offset, take));
      offset += take;

      if (offset < paragraph.size() && take == width && width > 1) {
        line.back() = '-';
        --offset;
      }
      renderer.drawString(x, y + row, line);
      ++row;
    }
  }
}