#ifndef ROBOGM_TILEVISUAL_H
#define ROBOGM_TILEVISUAL_H

#include <string>

#include "ui/renderer/Color.h"

struct TileVisual {
  std::string glyph = "  ";
  Color fg = Color::White();
  Color bg = Color::Black();
};

#endif  // ROBOGM_TILEVISUAL_H