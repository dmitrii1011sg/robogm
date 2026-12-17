#ifndef ROBOGM_COMMANDREGISTRY_H
#define ROBOGM_COMMANDREGISTRY_H

#include <optional>
#include <string>
#include <vector>

#include "core/serialization/toml/TomlDocument.h"
#include "input/GameCommand.h"

struct ControlLoadResult {
  bool success = true;
  std::string message;
};

class CommandRegistry {
 private:
  struct CommandMeta {
    GameCommand cmd;
    const char* name;
    int defaultKey;
    const char* defaultKeyStr;
  };

  std::vector<CommandBinding> activeBindings_;

  static const std::vector<CommandMeta>& getCommandSpecs();
  static std::vector<CommandBinding> createDefaultBindings();
  static std::optional<int> parseKeyName(const std::string& rawKey);

 public:
  CommandRegistry();

  const std::vector<CommandBinding>& getBindings() const {
    return activeBindings_;
  }
  void resetToDefaults();
  ControlLoadResult loadFromToml(const std::string& filePath);
  void saveDefaultToml(const std::string& filePath) const;
  ControlLoadResult parseBindings(const TomlDocument& doc);
};

#endif  // ROBOGM_COMMANDREGISTRY_H
