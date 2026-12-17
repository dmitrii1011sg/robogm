#ifndef ROBOGM_COLOR_H
#define ROBOGM_COLOR_H

#include <cstdint>

struct Color {
  uint8_t r = 0;
  uint8_t g = 0;
  uint8_t b = 0;

  constexpr bool operator==(const Color& other) const = default;

  static constexpr Color Black() { return {0, 0, 0}; }
  static constexpr Color White() { return {255, 255, 255}; }
  static constexpr Color Red() { return {220, 50, 47}; }
  static constexpr Color Green() { return {133, 153, 0}; }
  static constexpr Color Yellow() { return {181, 137, 0}; }
  static constexpr Color Blue() { return {38, 139, 210}; }
  static constexpr Color Magenta() { return {211, 54, 130}; }
  static constexpr Color Cyan() { return {42, 161, 152}; }
  static constexpr Color DarkGray() { return {60, 60, 60}; }
  static constexpr Color LightGray() { return {180, 180, 180}; }
};

#endif  // ROBOGM_COLOR_H