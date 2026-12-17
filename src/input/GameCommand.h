#ifndef ROBOGM_GAMECOMMAND_H
#define ROBOGM_GAMECOMMAND_H

#include <vector>

enum class GameCommand {
  None,
  MoveUp,
  MoveDown,
  MoveLeft,
  MoveRight,
  Select,
  Back,
  Quit,
  OpenAbilities,
  OpenInventory,
  OpenHelp,
  ToggleStandard,
  ToggleHighlightMovementCost,
  ToggleHighlightEnemies,
  ToggleHighlightImpassable,
  ToggleHighlightStatuses,
};

struct CommandBinding {
  GameCommand command;
  std::vector<int> keys;
};

#endif  // ROBOGM_GAMECOMMAND_H
