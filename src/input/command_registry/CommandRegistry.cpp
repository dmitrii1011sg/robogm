#include "CommandRegistry.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <unordered_map>
#include <unordered_set>

#include "core/serialization/toml/TomlParser.h"

CommandRegistry::CommandRegistry() { resetToDefaults(); }

const std::vector<CommandRegistry::CommandMeta>&
CommandRegistry::getCommandSpecs() {
  static const std::vector<CommandMeta> specs = {
      {GameCommand::MoveUp, "MoveUp", 'W', "w"},
      {GameCommand::MoveDown, "MoveDown", 'S', "s"},
      {GameCommand::MoveLeft, "MoveLeft", 'A', "a"},
      {GameCommand::MoveRight, "MoveRight", 'D', "d"},
      {GameCommand::Select, "Select", 13, "Enter"},
      {GameCommand::Back, "Back", 27, "Esc"},
      {GameCommand::Quit, "Quit", 'Q', "q"},
      {GameCommand::OpenAbilities, "OpenAbilities", 'E', "e"},
      {GameCommand::OpenInventory, "OpenInventory", 'I', "i"},
      {GameCommand::OpenHelp, "OpenHelp", 'H', "h"},
      {GameCommand::ToggleStandard, "ToggleStandard", '0', "0"},
      {GameCommand::ToggleHighlightMovementCost, "ToggleHighlightMovementCost",
       '1', "1"},
      {GameCommand::ToggleHighlightEnemies, "ToggleHighlightEnemies", '2', "2"},
      {GameCommand::ToggleHighlightImpassable, "ToggleHighlightImpassable", '3',
       "3"},
      {GameCommand::ToggleHighlightStatuses, "ToggleHighlightStatuses", '4',
       "4"}};
  return specs;
}

std::optional<int> CommandRegistry::parseKeyName(const std::string& rawKey) {
  if (rawKey.empty()) return std::nullopt;

  std::string lower = rawKey;
  std::transform(lower.begin(), lower.end(), lower.begin(),
                 [](unsigned char c) { return std::tolower(c); });

  if (lower == "enter" || lower == "return") return 13;
  if (lower == "esc" || lower == "escape") return 27;
  if (lower == "space") return ' ';
  if (lower == "tab") return '\t';

  if (rawKey.size() == 1) {
    const unsigned char ch = static_cast<unsigned char>(rawKey[0]);
    if (ch >= 33 && ch <= 126) {
      return std::toupper(ch);
    }
  }
  return std::nullopt;
}

std::vector<CommandBinding> CommandRegistry::createDefaultBindings() {
  std::vector<CommandBinding> defaults;
  for (const auto& spec : getCommandSpecs()) {
    defaults.push_back({spec.cmd, {spec.defaultKey}});
  }
  return defaults;
}

void CommandRegistry::resetToDefaults() {
  activeBindings_ = createDefaultBindings();
}

void CommandRegistry::saveDefaultToml(const std::string& filePath) const {
  TomlDocument doc;
  TomlParser parser;
  for (const auto& spec : getCommandSpecs()) {
    doc.setString("controls", spec.name, spec.defaultKeyStr);
  }
  parser.writeFile(filePath, doc);
}

ControlLoadResult CommandRegistry::parseBindings(const TomlDocument& doc) {
  const auto* section = doc.getSection("controls");
  if (!section) {
    resetToDefaults();
    return {false,
            "Controls error: missing [controls] section. Default controls "
            "applied."};
  }

  const auto& specs = getCommandSpecs();
  std::unordered_map<std::string, GameCommand> nameToCmd;
  for (const auto& spec : specs) {
    nameToCmd[spec.name] = spec.cmd;
  }

  for (const auto& [keyName, _] : *section) {
    if (nameToCmd.find(keyName) == nameToCmd.end()) {
      resetToDefaults();
      return {false, "Controls error: unknown command '" + keyName +
                         "'. Default controls applied."};
    }
  }

  std::unordered_set<int> usedKeys;
  std::vector<CommandBinding> parsedBindings;

  for (const auto& spec : specs) {
    const auto strVal = doc.getString("controls", spec.name);
    if (!strVal.has_value()) {
      resetToDefaults();
      return {false, std::string("Controls error: command '") + spec.name +
                         "' is missing or not a single string key. Default "
                         "controls applied."};
    }

    const auto keyCode = parseKeyName(*strVal);
    if (!keyCode.has_value()) {
      resetToDefaults();
      return {false, std::string("Controls error: invalid key '") + *strVal +
                         "' for '" + spec.name +
                         "'. Default controls applied."};
    }

    if (!usedKeys.insert(*keyCode).second) {
      resetToDefaults();
      return {false, std::string("Controls error: key '") + *strVal +
                         "' is assigned to multiple commands. Default controls "
                         "applied."};
    }

    parsedBindings.push_back({spec.cmd, {*keyCode}});
  }

  activeBindings_ = std::move(parsedBindings);
  return {true, ""};
}

ControlLoadResult CommandRegistry::loadFromToml(const std::string& filePath) {
  if (!std::filesystem::exists(filePath)) {
    resetToDefaults();
    saveDefaultToml(filePath);
    return {false, "Controls config not found. Default controls applied (" +
                       filePath + " created)."};
  }

  TomlDocument doc;
  TomlParser parser;
  try {
    doc = parser.parseFile(filePath);
  } catch (const std::exception& e) {
    resetToDefaults();
    return {false, std::string("Invalid controls TOML: ") + e.what() +
                       ". Default controls applied."};
  }

  if (!doc.getDuplicateKeys().empty()) {
    resetToDefaults();
    return {false, "Controls error: duplicate command '" +
                       doc.getDuplicateKeys().front() +
                       "'. Default controls applied."};
  }

  return parseBindings(doc);
}