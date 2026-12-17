#ifndef ROBOGM_STANDARDVISUALPOLICY_H
#define ROBOGM_STANDARDVISUALPOLICY_H

#include "ui/components/map/TileVisual.h"

class StandardVisualPolicy {
 public:
  TileVisual outOfBounds() const {
    return {"··", Color::Red(), Color::Black()};
  }
  TileVisual cursor() const { return {"[]", Color::Black(), Color::Magenta()}; }
  TileVisual hidden() const { return {"  ", Color::Black(), Color::Black()}; }
  TileVisual player() const { return {"❖ ", Color::White(), Color::Black()}; }
  TileVisual enemy(bool highlighted) const {
    return highlighted ? TileVisual{"◈ ", Color::White(), Color::Yellow()}
                       : TileVisual{"◈ ", Color::Red(), Color::Black()};
  }
  TileVisual factory(bool visible) const {
    return {"⚙ ", visible ? Color::Yellow() : Color::DarkGray(),
            Color::Black()};
  }
  TileVisual wall(bool visible, bool highlighted) const {
    if (highlighted) {
      return {"██", Color::Yellow(), Color::Red()};
    }
    return {visible ? "██" : "▒▒", Color::Red(), Color::Black()};
  }
  TileVisual floor(bool visible) const {
    return {visible ? "  " : "··", visible ? Color::Red() : Color::DarkGray(),
            Color::Black()};
  }
  TileVisual statusMarker(bool multiple) const {
    return {multiple ? "★ " : "✦ ", Color::Black(), Color::Cyan()};
  }
  Color movementCostColor(bool visible) const {
    return visible ? Color::Yellow() : Color::DarkGray();
  }
};

#endif  // ROBOGM_STANDARDVISUALPOLICY_H