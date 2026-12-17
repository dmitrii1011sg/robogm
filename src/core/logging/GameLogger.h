#ifndef ROBOGM_GAMELOGGER_H
#define ROBOGM_GAMELOGGER_H

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>

#include "core/events/Event.h"
#include "core/events/ScopedConnection.h"
#include "core/logging/LogCategory.h"

template <bool SplitFiles>
class GameLogger {
 private:
  LogCategory filterMask_;
  std::string baseDir_;
  std::ofstream infoFile_;
  std::ofstream errorFile_;
  std::ofstream combinedFile_;

  void ensureFilesOpened() {
    if (filterMask_ == LogCategory::None) return;

    if constexpr (SplitFiles) {
      if (!infoFile_.is_open() &&
          hasLogCategory(filterMask_,
                         LogCategory::AppInfo | LogCategory::GameInfo)) {
        infoFile_.open(baseDir_ + "info.log", std::ios::app);
      }
      if (!errorFile_.is_open() &&
          hasLogCategory(filterMask_,
                         LogCategory::AppError | LogCategory::GameError)) {
        errorFile_.open(baseDir_ + "error.log", std::ios::app);
      }
    } else if (!combinedFile_.is_open()) {
      combinedFile_.open(baseDir_ + "game.log", std::ios::app);
    }
  }

  static std::string getTimestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t nowTime = std::chrono::system_clock::to_time_t(now);
    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &nowTime);
#else
    localtime_r(&nowTime, &tmBuf);
#endif
    std::ostringstream ss;
    ss << std::put_time(&tmBuf, "%Y-%m-%d %H:%M:%S");
    return ss.str();
  }

  static const char* categoryToString(LogCategory category) {
    switch (category) {
      case LogCategory::AppInfo:
        return "APP_INFO";
      case LogCategory::GameInfo:
        return "GAME_INFO";
      case LogCategory::AppError:
        return "APP_ERROR";
      case LogCategory::GameError:
        return "GAME_ERROR";
      default:
        return "UNKNOWN";
    }
  }

 public:
  explicit GameLogger(LogCategory filterMask = LogCategory::All,
                      std::string baseDir = "")
      : filterMask_(filterMask), baseDir_(std::move(baseDir)) {
    ensureFilesOpened();
  }

  void setFilterMask(LogCategory mask) {
    filterMask_ = mask;
    ensureFilesOpened();
  }

  LogCategory getFilterMask() const { return filterMask_; }

  ScopedConnection observe(
      const Event<LogCategory, const std::string&>& source) {
    return source.subscribe(
        [this](LogCategory cat, const std::string& msg) { log(cat, msg); });
  }

  void log(LogCategory category, const std::string& message) {
    if (!hasLogCategory(filterMask_, category)) return;

    const std::string line = "[" + getTimestamp() + "] [" +
                             categoryToString(category) + "] " + message + "\n";

    if constexpr (SplitFiles) {
      if (category == LogCategory::AppError ||
          category == LogCategory::GameError) {
        if (errorFile_.is_open()) {
          errorFile_ << line << std::flush;
        }
      } else if (infoFile_.is_open()) {
        infoFile_ << line << std::flush;
      }
    } else if (combinedFile_.is_open()) {
      combinedFile_ << line << std::flush;
    }
  }
};

#endif  // ROBOGM_GAMELOGGER_H