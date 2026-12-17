#ifndef ROBOGM_FILEVISUALPOLICY_H
#define ROBOGM_FILEVISUALPOLICY_H

#include <string>

#include "ui/components/map/TileVisual.h"
#include "ui/renderer/Color.h"

class FileVisualPolicy {
 public:
  explicit FileVisualPolicy(const std::string& filePath = "theme.toml");

  TileVisual outOfBounds() const { return outOfBounds_; }
  TileVisual cursor() const { return cursor_; }
  TileVisual hidden() const { return hidden_; }
  TileVisual player() const { return player_; }
  TileVisual enemy(bool highlighted) const {
    return highlighted ? enemyHighlight_ : enemy_;
  }
  TileVisual factory(bool visible) const {
    return visible ? factoryVisible_ : factoryExplored_;
  }
  TileVisual wall(bool visible, bool highlighted) const {
    if (highlighted) return wallHighlight_;
    return visible ? wallVisible_ : wallExplored_;
  }
  TileVisual floor(bool visible) const {
    return visible ? floorVisible_ : floorExplored_;
  }
  TileVisual statusMarker(bool multiple) const {
    return multiple ? statusMulti_ : statusSingle_;
  }
  Color movementCostColor(bool visible) const {
    return visible ? moveCostVisible_ : moveCostExplored_;
  }

 private:
  TileVisual outOfBounds_;
  TileVisual cursor_;
  TileVisual hidden_;
  TileVisual player_;
  TileVisual enemy_;
  TileVisual enemyHighlight_;
  TileVisual factoryVisible_;
  TileVisual factoryExplored_;
  TileVisual wallVisible_;
  TileVisual wallExplored_;
  TileVisual wallHighlight_;
  TileVisual floorVisible_;
  TileVisual floorExplored_;
  TileVisual statusSingle_;
  TileVisual statusMulti_;
  Color moveCostVisible_;
  Color moveCostExplored_;

  void initFromDefaults();
  static void writeDefaultFile(const std::string& filePath);
  static Color parseColor(const std::string& name, Color fallback);
};

#endif  // ROBOGM_FILEVISUALPOLICY_H