#ifndef ROBOGM_SAVEOPERATIONRESULT_H
#define ROBOGM_SAVEOPERATIONRESULT_H

#include <memory>
#include <string>

#include "core/game/base/IGame.h"

struct SaveOperationResult {
  bool success = false;
  std::string message;
  std::unique_ptr<IGame> loadedGame = nullptr;
  bool useCustomTheme = false;
};

#endif  // ROBOGM_SAVEOPERATIONRESULT_H