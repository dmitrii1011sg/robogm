#include "CliInputController.h"

#include <cctype>

#ifdef _WIN32
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

CliInputController::CliInputController(const CommandRegistry& registry) {
  reloadBindings(registry);
}

void CliInputController::reloadBindings(const CommandRegistry& registry) {
  keyBindings_.clear();

  for (const CommandBinding& binding : registry.getBindings()) {
    for (int key : binding.keys) {
      keyBindings_[key] = binding.command;
    }
  }
}

int CliInputController::getKey() {
#ifdef _WIN32
  HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
  INPUT_RECORD record{};
  DWORD eventsRead = 0;

  while (ReadConsoleInputW(hIn, &record, 1, &eventsRead)) {
    if (record.EventType == KEY_EVENT && record.Event.KeyEvent.bKeyDown) {
      const WORD vk = record.Event.KeyEvent.wVirtualKeyCode;
      if (vk == VK_SHIFT || vk == VK_CONTROL || vk == VK_MENU ||
          vk == VK_CAPITAL) {
        continue;
      }
      if (vk == 10) return 13;
      return static_cast<int>(vk);
    }
  }
  return 0;
#else
  termios oldt{};
  tcgetattr(STDIN_FILENO, &oldt);
  termios newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  const char c = static_cast<char>(getchar());
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  if (c == 10) return 13;
  return std::toupper(static_cast<unsigned char>(c));
#endif
}

GameCommand CliInputController::getCommand() {
  const int key = getKey();
  const auto it = keyBindings_.find(key);
  if (it != keyBindings_.end()) {
    return it->second;
  }
  return GameCommand::None;
}