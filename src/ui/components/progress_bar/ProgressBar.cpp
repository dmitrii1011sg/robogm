#include "ProgressBar.h"

#include <algorithm>
#include <cmath>

ProgressBar::ProgressBar(std::string label, int current, int max,
                         Color fillColor, Color emptyColor, bool showValue,
                         int labelWidth)
    : label_(std::move(label)),
      current_(current),
      max_(max),
      fillColor_(fillColor),
      emptyColor_(emptyColor),
      showValue_(showValue),
      labelWidth_(labelWidth) {}

void ProgressBar::setValue(int current, int max) {
  current_ = current;
  max_ = max;
}

void ProgressBar::draw(IRenderer& renderer, int x, int y, int width,
                       int height) const {
  if (width <= 0 || height <= 0) return;

  const std::string prefix = buildPrefix();
  const std::string value = buildValue();

  const int barWidth = width - (prefix.size() + value.size());

  renderer.setColor(Color::White(), Color::Black());
  renderer.drawString(x, y, prefix);

  const int barX = x + prefix.size();
  if (barWidth > 0) {
    drawBar(renderer, barX, y, barWidth);
  }

  renderer.setColor(Color::White(), Color::Black());
  renderer.drawString(barX + std::max(barWidth, 0), y, value);
  renderer.resetColor();
}

std::string ProgressBar::buildPrefix() const {
  if (label_.empty()) return "";

  std::string prefix = label_ + ":";
  if (prefix.size() < labelWidth_) {
    prefix.append(labelWidth_ - prefix.size(), ' ');
  }

  return prefix;
}

std::string ProgressBar::buildValue() const {
  if (!showValue_) {
    return "";
  }

  const int fixedValueWidth = 8;
  std::string value = std::to_string(current_) + "/" + std::to_string(max_);
  if (value.size() < fixedValueWidth - 1) {
    value.insert(0, fixedValueWidth - 1 - value.size(), ' ');
  }

  return " " + value;
}

void ProgressBar::drawBar(IRenderer& renderer, int x, int y, int width) const {
  if (width <= 0 || max_ <= 0) {
    return;
  }

  const int clampedCurrent = std::clamp(current_, 0, max_);
  int filledCount = (clampedCurrent * width + max_ / 2) / max_;

  if (clampedCurrent > 0 && filledCount == 0) {
    filledCount = 1;
  }

  if (clampedCurrent < max_ && filledCount == width) {
    filledCount = width - 1;
  }

  if (filledCount > 0) {
    std::string filledStr;
    for (int i = 0; i < filledCount; ++i) filledStr += "█";

    renderer.setColor(fillColor_, Color::Black());
    renderer.drawString(x, y, filledStr);
  }

  if (filledCount < width) {
    std::string emptyStr;
    for (int i = 0; i < width - filledCount; ++i) emptyStr += "░";

    renderer.setColor(emptyColor_, Color::Black());
    renderer.drawString(x + filledCount, y, emptyStr);
  }
}
