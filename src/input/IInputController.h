#ifndef ROBOGM_IINPUTCONTROLLER_H
#define ROBOGM_IINPUTCONTROLLER_H

#include "input/GameCommand.h"

class IInputController {
 public:
  virtual ~IInputController() = default;
  virtual GameCommand getCommand() = 0;
};

#endif  // ROBOGM_IINPUTCONTROLLER_H
