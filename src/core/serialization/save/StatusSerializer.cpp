#include "StatusSerializer.h"

#include <stdexcept>

#include "core/statuses/attack_boost_status/AttackBoostStatus.h"
#include "core/statuses/burn_status/BurnStatus.h"
#include "core/statuses/item_grant_status/ItemGrantStatus.h"
#include "core/statuses/overload_status/OverloadStatus.h"
#include "core/statuses/shield_status/ShieldStatus.h"
#include "core/statuses/slow_status/SlowStatus.h"

void StatusSerializer::serialize(TomlDocument& doc, const std::string& section,
                                 const IStatus& status) const {
  const std::string id = status.getId();
  doc.setString(section, "id", id);

  if (const auto* burn = dynamic_cast<const BurnStatus*>(&status)) {
    doc.setInt(section, "duration", burn->getDurationTurns());
    doc.setInt(section, "damage", burn->getDamagePerTurn());
  } else if (const auto* slow = dynamic_cast<const SlowStatus*>(&status)) {
    doc.setInt(section, "duration", slow->getDurationTurns());
    doc.setBool(section, "just_applied", slow->isJustApplied());
  } else if (const auto* shield = dynamic_cast<const ShieldStatus*>(&status)) {
    doc.setInt(section, "points", shield->getShieldPoints());
  } else if (const auto* boost =
                 dynamic_cast<const AttackBoostStatus*>(&status)) {
    doc.setInt(section, "duration", boost->getDurationTurns());
    doc.setInt(section, "bonus", boost->getBonusAttack());
  } else if (const auto* grant =
                 dynamic_cast<const ItemGrantStatus*>(&status)) {
    doc.setInt(section, "item_type", static_cast<int>(grant->getItem().type));
    doc.setInt(section, "item_value", grant->getItem().value);
  } else if (dynamic_cast<const OverloadStatus*>(&status) == nullptr) {
    throw std::runtime_error("Unsupported status type for serialization: " +
                             id);
  }
}

std::shared_ptr<IStatus> StatusSerializer::deserialize(
    const TomlDocument& doc, const std::string& section) const {
  const auto idOpt = doc.getString(section, "id");
  if (!idOpt) {
    throw std::runtime_error("Missing status id in " + section);
  }
  const std::string& id = *idOpt;

  if (id == "overload") {
    return std::make_shared<OverloadStatus>();
  }
  if (id == "burn") {
    const auto dur = doc.getInt(section, "duration");
    const auto dmg = doc.getInt(section, "damage");
    if (!dur || !dmg || *dur <= 0 || *dmg < 0) {
      throw std::runtime_error("Invalid burn status in " + section);
    }
    return std::make_shared<BurnStatus>(*dur, *dmg);
  }
  if (id == "slow") {
    const auto dur = doc.getInt(section, "duration");
    const auto justApp = doc.getBool(section, "just_applied");
    if (!dur || *dur <= 0) {
      throw std::runtime_error("Invalid slow status in " + section);
    }
    auto st = std::make_shared<SlowStatus>(*dur);
    if (justApp.has_value()) {
      st->setJustApplied(*justApp);
    }
    return st;
  }
  if (id == "shield") {
    const auto pts = doc.getInt(section, "points");
    if (!pts || *pts <= 0) {
      throw std::runtime_error("Invalid shield status in " + section);
    }
    return std::make_shared<ShieldStatus>(*pts);
  }
  if (id == "attack_boost") {
    const auto dur = doc.getInt(section, "duration");
    const auto bonus = doc.getInt(section, "bonus");
    if (!dur || !bonus || *dur <= 0 || *bonus < 0) {
      throw std::runtime_error("Invalid attack_boost status in " + section);
    }
    return std::make_shared<AttackBoostStatus>(*dur, *bonus, true);
  }
  if (id == "item_grant") {
    const auto typeInt = doc.getInt(section, "item_type");
    const auto val = doc.getInt(section, "item_value");
    if (!typeInt || !val || *typeInt < 0 || *typeInt > 2 || *val <= 0) {
      throw std::runtime_error("Invalid item_grant status in " + section);
    }
    return std::make_shared<ItemGrantStatus>(
        Item{static_cast<ItemType>(*typeInt), *val});
  }

  throw std::runtime_error("Unknown status id: " + id);
}
