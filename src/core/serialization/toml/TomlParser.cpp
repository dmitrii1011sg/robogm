#include "TomlParser.h"

#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

std::string_view TomlParser::stripComment(std::string_view line) {
  bool inQuotes = false;
  for (std::size_t i = 0; i < line.size(); ++i) {
    if (line[i] == '"' && (i == 0 || line[i - 1] != '\\')) {
      inQuotes = !inQuotes;
    } else if (line[i] == '#' && !inQuotes) {
      return line.substr(0, i);
    }
  }
  return line;
}

bool TomlParser::isValidIdentifier(std::string_view id) {
  if (id.empty()) return false;
  for (unsigned char c : id) {
    if (!(std::isalnum(c) || c == '_' || c == '-' || c == '.')) {
      return false;
    }
  }
  return true;
}

TomlDocument TomlParser::parseFile(const std::string& filePath) const {
  std::ifstream file(filePath);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot open TOML file: " + filePath);
  }
  std::ostringstream buffer;
  buffer << file.rdbuf();
  return parseString(buffer.str());
}

TomlDocument TomlParser::parseString(const std::string& content) const {
  TomlDocument doc;
  std::istringstream stream(content);
  std::string rawLine;
  std::string currentSection = "global";
  std::unordered_map<std::string, int> arrayTableCounters;
  int lineNumber = 0;

  while (std::getline(stream, rawLine)) {
    ++lineNumber;
    const std::string_view line = TomlDocument::trim(stripComment(rawLine));
    if (line.empty()) continue;

    if (line.size() >= 4 && line.starts_with("[[") && line.ends_with("]]")) {
      const std::string_view baseName =
          TomlDocument::trim(line.substr(2, line.size() - 4));
      if (!isValidIdentifier(baseName)) {
        throw std::runtime_error("Invalid array table header at line " +
                                 std::to_string(lineNumber));
      }
      const std::string baseStr(baseName);
      const int idx = arrayTableCounters[baseStr]++;
      currentSection = baseStr + "." + std::to_string(idx);
      doc.registerSection(currentSection, true);
      continue;
    }

    if (line.front() == '[' && line.back() == ']') {
      const std::string_view secName =
          TomlDocument::trim(line.substr(1, line.size() - 2));
      if (!isValidIdentifier(secName)) {
        throw std::runtime_error("Invalid section header at line " +
                                 std::to_string(lineNumber));
      }
      currentSection = std::string(secName);
      doc.registerSection(currentSection, true);
      continue;
    }

    const std::size_t eqPos = line.find('=');
    if (eqPos == std::string_view::npos) {
      throw std::runtime_error("Syntax error (expected '=') at line " +
                               std::to_string(lineNumber));
    }

    const std::string_view key = TomlDocument::trim(line.substr(0, eqPos));
    const std::string_view val = TomlDocument::trim(line.substr(eqPos + 1));
    if (!isValidIdentifier(key) || val.empty()) {
      throw std::runtime_error("Invalid key or empty value at line " +
                               std::to_string(lineNumber));
    }

    doc.setRaw(currentSection, std::string(key), std::string(val), true);
  }

  return doc;
}

std::string TomlParser::serialize(const TomlDocument& doc) const {
  std::ostringstream out;
  for (const std::string& section : doc.getSectionOrder()) {
    const auto* table = doc.getSection(section);
    if (!table || table->empty()) continue;

    if (section != "global") {
      out << "[" << section << "]\n";
    }
    for (const auto& [key, val] : *table) {
      out << key << " = " << val << "\n";
    }
    out << "\n";
  }
  return out.str();
}

void TomlParser::writeFile(const std::string& filePath,
                           const TomlDocument& doc) const {
  std::ofstream file(filePath);
  if (!file.is_open()) {
    throw std::runtime_error("Cannot write TOML file: " + filePath);
  }
  file << serialize(doc);
}