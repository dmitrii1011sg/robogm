#ifndef ROBOGM_TOMLPARSER_H
#define ROBOGM_TOMLPARSER_H

#include <string>
#include <string_view>

#include "core/serialization/toml/TomlDocument.h"

class TomlParser {
 private:
  static std::string_view stripComment(std::string_view line);
  static bool isValidIdentifier(std::string_view id);

 public:
  TomlDocument parseFile(const std::string& filePath) const;
  TomlDocument parseString(const std::string& content) const;
  void writeFile(const std::string& filePath, const TomlDocument& doc) const;
  std::string serialize(const TomlDocument& doc) const;
};

#endif  // ROBOGM_TOMLPARSER_H