#include "TomlDocument.h"

#include <cctype>
#include <charconv>

std::string_view TomlDocument::trim(std::string_view sv) {
  std::size_t start = 0;
  while (start < sv.size() &&
         std::isspace(static_cast<unsigned char>(sv[start]))) {
    ++start;
  }

  std::size_t end = sv.size();
  while (end > start && std::isspace(static_cast<unsigned char>(sv[end - 1]))) {
    --end;
  }

  return sv.substr(start, end - start);
}

std::string TomlDocument::unquote(std::string_view raw) {
  std::string_view t = trim(raw);
  if (t.size() >= 2 && t.front() == '"' && t.back() == '"') {
    std::string out;
    out.reserve(t.size() - 2);
    for (std::size_t i = 1; i + 1 < t.size(); ++i) {
      if (t[i] == '\\' && i + 2 < t.size()) {
        const char next = t[i + 1];
        if (next == '"' || next == '\\') {
          out.push_back(next);
          ++i;
          continue;
        }
        if (next == 'n') {
          out.push_back('\n');
          ++i;
          continue;
        }
      }
      out.push_back(t[i]);
    }
    return out;
  }
  return std::string(t);
}

std::string TomlDocument::escapeString(std::string_view s) {
  std::string out;
  out.reserve(s.size() + 2);
  out.push_back('"');

  for (char c : s) {
    if (c == '"') {
      out += "\\\"";
    } else if (c == '\\') {
      out += "\\\\";
    } else if (c == '\n') {
      out += "\\n";
    } else {
      out.push_back(c);
    }
  }

  out.push_back('"');
  return out;
}

void TomlDocument::ensureSection(const std::string& section) {
  if (sections_.find(section) == sections_.end()) {
    sectionOrder_.push_back(section);
    sections_.emplace(section, Table{});
  }
}

void TomlDocument::registerSection(const std::string& section,
                                   bool trackDuplicates) {
  if (trackDuplicates && !declaredSections_.insert(section).second) {
    duplicateKeys_.push_back("[" + section + "]");
  }
  ensureSection(section);
}

void TomlDocument::setRaw(const std::string& section, const std::string& key,
                          const std::string& rawValue, bool trackDuplicates) {
  ensureSection(section);
  auto& table = sections_[section];
  if (trackDuplicates && table.find(key) != table.end()) {
    duplicateKeys_.push_back(section + "." + key);
  }
  table[key] = rawValue;
}

void TomlDocument::setString(const std::string& section, const std::string& key,
                             const std::string& value) {
  setRaw(section, key, escapeString(value));
}

void TomlDocument::setInt(const std::string& section, const std::string& key,
                          int value) {
  setRaw(section, key, std::to_string(value));
}

void TomlDocument::setBool(const std::string& section, const std::string& key,
                           bool value) {
  setRaw(section, key, value ? "true" : "false");
}

bool TomlDocument::hasSection(const std::string& section) const {
  return sections_.find(section) != sections_.end();
}

const TomlDocument::Table* TomlDocument::getSection(
    const std::string& section) const {
  const auto it = sections_.find(section);
  return it != sections_.end() ? &it->second : nullptr;
}

std::optional<std::string_view> TomlDocument::getTrimmedRaw(
    const std::string& section, const std::string& key) const {
  const Table* tbl = getSection(section);
  if (!tbl) return std::nullopt;

  const auto it = tbl->find(key);
  if (it == tbl->end()) return std::nullopt;

  return trim(it->second);
}

std::optional<std::string> TomlDocument::getString(
    const std::string& section, const std::string& key) const {
  const auto raw = getTrimmedRaw(section, key);
  if (!raw || raw->size() < 2 || raw->front() != '"' || raw->back() != '"') {
    return std::nullopt;
  }
  return unquote(*raw);
}

std::optional<int> TomlDocument::getInt(const std::string& section,
                                        const std::string& key) const {
  const auto raw = getTrimmedRaw(section, key);
  if (!raw || raw->empty()) return std::nullopt;

  int value = 0;
  const char* begin = raw->data();
  const char* end = begin + raw->size();
  const auto [ptr, ec] = std::from_chars(begin, end, value);

  if (ec != std::errc{} || ptr != end) {
    return std::nullopt;
  }
  return value;
}

std::optional<bool> TomlDocument::getBool(const std::string& section,
                                          const std::string& key) const {
  const auto raw = getTrimmedRaw(section, key);
  if (!raw) return std::nullopt;

  if (*raw == "true") return true;
  if (*raw == "false") return false;
  return std::nullopt;
}