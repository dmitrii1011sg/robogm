#ifndef ROBOGM_STATUSSERIALIZER_H
#define ROBOGM_STATUSSERIALIZER_H

#include <memory>
#include <string>

#include "core/serialization/toml/TomlDocument.h"
#include "core/statuses/IStatus.h"

class StatusSerializer {
 public:
  void serialize(TomlDocument& doc, const std::string& section,
                 const IStatus& status) const;
  std::shared_ptr<IStatus> deserialize(const TomlDocument& doc,
                                       const std::string& section) const;
};

#endif  // ROBOGM_STATUSSERIALIZER_H