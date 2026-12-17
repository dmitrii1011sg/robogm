#include "CliRenderer.h"

#include <format>

CliRenderer::CliRenderer(int w, int h) : width_(w), height_(h) {
  if (w <= 0 || h <= 0) {
    throw std::invalid_argument("Renderer's width and height must be positive");
  }

  std::locale::global(std::locale(""));
  std::cout.imbue(std::locale());

#ifdef _WIN32
  SetConsoleCP(CP_UTF8);
  SetConsoleOutputCP(CP_UTF8);

  HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
  DWORD dwMode = 0;
  GetConsoleMode(hOut, &dwMode);
  dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
  SetConsoleMode(hOut, dwMode);
#endif

  buffer_.resize(width_ * height_);
}

CliRenderer::~CliRenderer() { std::cout << "\033[?25h\033[0m" << std::flush; }

void CliRenderer::clear() {
  for (RenderCell& cell : buffer_) {
    cell.ch = " ";
    cell.fg = Color::White();
    cell.bg = Color::Black();
  }
}

void CliRenderer::resize(int width, int height) {
  if (width <= 0 || height <= 0) {
    throw std::invalid_argument("Renderer's width and height must be positive");
  }
  if (width_ == width && height_ == height) {
    return;
  }

  width_ = width;
  height_ = height;
  buffer_.assign(width_ * height_, RenderCell{});
  std::cout << "\033[2J\033[H" << std::flush;
}

void CliRenderer::setColor(Color foreground, Color background) {
  currentFg_ = foreground;
  currentBg_ = background;
}

void CliRenderer::resetColor() {
  currentFg_ = Color::White();
  currentBg_ = Color::Black();
}

void CliRenderer::drawString(int x, int y, const std::string& text) {
  if (y < 0 || y >= height_) {
    return;
  }

  int currentX = x;
  size_t i = 0;

  while (i < text.size() && currentX < width_) {
    const unsigned char c = text[i];
    int charLen = 1;

    if ((c & 0x80) == 0x00)
      charLen = 1;
    else if ((c & 0xE0) == 0xC0)
      charLen = 2;
    else if ((c & 0xF0) == 0xE0)
      charLen = 3;
    else if ((c & 0xF8) == 0xF0)
      charLen = 4;

    if (i + charLen > text.size()) break;

    if (currentX >= 0) {
      const size_t index = y * width_ + currentX;
      buffer_[index].ch = text.substr(i, charLen);
      buffer_[index].fg = currentFg_;
      buffer_[index].bg = currentBg_;
    }

    i += charLen;
    currentX++;
  }
}

void CliRenderer::present() {
  std::string frameBuffer;
  frameBuffer.reserve(width_ * height_ * 35);

  frameBuffer += "\033[?25l";
  frameBuffer += "\033[H";

  Color lastFg = Color::Black();
  Color lastBg = Color::Black();
  bool firstCell = true;

  for (int y = 0; y < height_; ++y) {
    for (int x = 0; x < width_; ++x) {
      const RenderCell& cell = buffer_[y * width_ + x];

      if (firstCell || cell.fg != lastFg || cell.bg != lastBg) {
        std::format_to(std::back_inserter(frameBuffer),
                       "\033[38;2;{};{};{};48;2;{};{};{}m", cell.fg.r,
                       cell.fg.g, cell.fg.b, cell.bg.r, cell.bg.g, cell.bg.b);

        lastFg = cell.fg;
        lastBg = cell.bg;
        firstCell = false;
      }

      frameBuffer += cell.ch;
    }
    frameBuffer += '\n';
  }

  frameBuffer += "\033[0m";
  std::cout << frameBuffer << std::flush;
}
