#ifndef ROBOGM_APPPATHS_H
#define ROBOGM_APPPATHS_H

#include <string_view>

struct AppPaths {
  static constexpr std::string_view CONTROLS_FILE = "controls.toml";
  static constexpr std::string_view SAVE_FILE = "savegame.toml";
  static constexpr std::string_view LEVELS_FILE = "levels.txt";
  static constexpr std::string_view THEME_FILE = "theme.toml";
};

#endif  // ROBOGM_APPPATHS_H
