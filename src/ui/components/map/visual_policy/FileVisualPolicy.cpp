#include "FileVisualPolicy.h"

#include <filesystem>

#include "core/serialization/toml/TomlParser.h"
#include "ui/components/map/visual_policy/StandardVisualPolicy.h"

FileVisualPolicy::FileVisualPolicy(const std::string& filePath) {
  initFromDefaults();

  if (!std::filesystem::exists(filePath)) {
    writeDefaultFile(filePath);
    return;
  }

  TomlParser parser;
  TomlDocument doc = parser.parseFile(filePath);

  auto loadTile = [&doc](const std::string& sec, TileVisual& target) {
    if (const auto g = doc.getString(sec, "glyph"); g && !g->empty()) {
      target.glyph = *g;
    }
    if (const auto fg = doc.getString(sec, "fg")) {
      target.fg = parseColor(*fg, target.fg);
    }
    if (const auto bg = doc.getString(sec, "bg")) {
      target.bg = parseColor(*bg, target.bg);
    }
  };

  loadTile("player", player_);
  loadTile("enemy", enemy_);
  loadTile("enemy_highlight", enemyHighlight_);
  loadTile("factory_visible", factoryVisible_);
  loadTile("factory_explored", factoryExplored_);
  loadTile("wall_visible", wallVisible_);
  loadTile("wall_explored", wallExplored_);
  loadTile("wall_highlight", wallHighlight_);
  loadTile("floor_visible", floorVisible_);
  loadTile("floor_explored", floorExplored_);
  loadTile("status_single", statusSingle_);
  loadTile("status_multi", statusMulti_);
  loadTile("cursor", cursor_);
}

void FileVisualPolicy::initFromDefaults() {
  StandardVisualPolicy def;
  outOfBounds_ = def.outOfBounds();
  cursor_ = def.cursor();
  hidden_ = def.hidden();
  player_ = def.player();
  enemy_ = def.enemy(false);
  enemyHighlight_ = def.enemy(true);
  factoryVisible_ = def.factory(true);
  factoryExplored_ = def.factory(false);
  wallVisible_ = def.wall(true, false);
  wallExplored_ = def.wall(false, false);
  wallHighlight_ = def.wall(true, true);
  floorVisible_ = def.floor(true);
  floorExplored_ = def.floor(false);
  statusSingle_ = def.statusMarker(false);
  statusMulti_ = def.statusMarker(true);
  moveCostVisible_ = def.movementCostColor(true);
  moveCostExplored_ = def.movementCostColor(false);
}

void FileVisualPolicy::writeDefaultFile(const std::string& filePath) {
  TomlDocument doc;
  auto saveTile = [&doc](const std::string& sec, const char* glyph,
                         const char* fg, const char* bg) {
    doc.setString(sec, "glyph", glyph);
    doc.setString(sec, "fg", fg);
    doc.setString(sec, "bg", bg);
  };

  saveTile("player", "@ ", "cyan", "black");
  saveTile("enemy", "E ", "magenta", "black");
  saveTile("enemy_highlight", "E ", "black", "yellow");
  saveTile("factory_visible", "F ", "yellow", "black");
  saveTile("factory_explored", "F ", "dark_gray", "black");
  saveTile("wall_visible", "##", "light_gray", "black");
  saveTile("wall_explored", "::", "dark_gray", "black");
  saveTile("wall_highlight", "##", "yellow", "red");
  saveTile("floor_visible", ". ", "dark_gray", "black");
  saveTile("floor_explored", "  ", "black", "black");
  saveTile("status_single", "? ", "black", "green");
  saveTile("status_multi", "! ", "black", "yellow");
  saveTile("cursor", "<>", "black", "cyan");

  TomlParser parser;
  parser.writeFile(filePath, doc);
}

Color FileVisualPolicy::parseColor(const std::string& name, Color fallback) {
  if (name == "black") return Color::Black();
  if (name == "white") return Color::White();
  if (name == "red") return Color::Red();
  if (name == "green") return Color::Green();
  if (name == "yellow") return Color::Yellow();
  if (name == "blue") return Color::Blue();
  if (name == "magenta") return Color::Magenta();
  if (name == "cyan") return Color::Cyan();
  if (name == "dark_gray") return Color::DarkGray();
  if (name == "light_gray") return Color::LightGray();
  return fallback;
}