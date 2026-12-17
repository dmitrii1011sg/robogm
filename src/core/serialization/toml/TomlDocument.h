#ifndef ROBOGM_TOMLDOCUMENT_H
#define ROBOGM_TOMLDOCUMENT_H

#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class TomlDocument {
 public:
  using Table = std::unordered_map<std::string, std::string>;

 private:
  std::unordered_map<std::string, Table> sections_;
  std::vector<std::string> sectionOrder_;
  std::unordered_set<std::string> declaredSections_;
  std::vector<std::string> duplicateKeys_;

  void ensureSection(const std::string& section);
  std::optional<std::string_view> getTrimmedRaw(const std::string& section,
                                                const std::string& key) const;

  static std::string unquote(std::string_view raw);
  static std::string escapeString(std::string_view s);

 public:
  void registerSection(const std::string& section,
                       bool trackDuplicates = false);

  void setRaw(const std::string& section, const std::string& key,
              const std::string& rawValue, bool trackDuplicates = false);

  void setString(const std::string& section, const std::string& key,
                 const std::string& value);
  void setInt(const std::string& section, const std::string& key, int value);
  void setBool(const std::string& section, const std::string& key, bool value);

  bool hasSection(const std::string& section) const;
  const Table* getSection(const std::string& section) const;
  const std::vector<std::string>& getSectionOrder() const {
    return sectionOrder_;
  }
  const std::vector<std::string>& getDuplicateKeys() const {
    return duplicateKeys_;
  }

  std::optional<std::string> getString(const std::string& section,
                                       const std::string& key) const;
  std::optional<int> getInt(const std::string& section,
                            const std::string& key) const;
  std::optional<bool> getBool(const std::string& section,
                              const std::string& key) const;

  static std::string_view trim(std::string_view sv);
};

#endif  // ROBOGM_TOMLDOCUMENT_H