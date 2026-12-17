#ifndef ROBOGM_CLIINPUTCONTROLLER_H
#define ROBOGM_CLIINPUTCONTROLLER_H

#include <unordered_map>

#include "input/IInputController.h"
#include "input/command_registry/CommandRegistry.h"

class CliInputController : public IInputController {
 private:
  std::unordered_map<int, GameCommand> keyBindings_;

  int getKey();

 public:
  explicit CliInputController(const CommandRegistry& registry);
  ~CliInputController() override = default;

  void reloadBindings(const CommandRegistry& registry);
  GameCommand getCommand() override;
};

#endif  // ROBOGM_CLIINPUTCONTROLLER_H