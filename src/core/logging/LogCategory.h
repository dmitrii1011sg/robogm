#ifndef ROBOGM_LOGCATEGORY_H
#define ROBOGM_LOGCATEGORY_H

#include <cstdint>

enum class LogCategory : uint8_t {
  None = 0,
  AppInfo = 1 << 0,
  GameInfo = 1 << 1,
  AppError = 1 << 2,
  GameError = 1 << 3,
  All = AppInfo | GameInfo | AppError | GameError
};

inline constexpr LogCategory operator|(LogCategory a, LogCategory b) {
  return static_cast<LogCategory>(static_cast<uint8_t>(a) |
                                  static_cast<uint8_t>(b));
}

inline constexpr LogCategory operator&(LogCategory a, LogCategory b) {
  return static_cast<LogCategory>(static_cast<uint8_t>(a) &
                                  static_cast<uint8_t>(b));
}

inline constexpr bool hasLogCategory(LogCategory mask, LogCategory flag) {
  return (static_cast<uint8_t>(mask) & static_cast<uint8_t>(flag)) != 0;
}

#endif  // ROBOGM_LOGCATEGORY_H