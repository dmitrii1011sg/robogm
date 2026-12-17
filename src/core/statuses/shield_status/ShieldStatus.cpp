#include "ShieldStatus.h"

#include <stdexcept>

#include "core/entities/robot/Robot.h"

ShieldStatus::ShieldStatus(int shieldPoints) : shieldPoints_(shieldPoints) {
  if (shieldPoints <= 0) {
    throw std::invalid_argument("Shield points must be > 0");
  }
}

std::string ShieldStatus::getId() const { return "shield"; }

std::string ShieldStatus::getName() const {
  return "Shield(" + std::to_string(shieldPoints_) + ")";
}

bool ShieldStatus::isExpired() const { return shieldPoints_ <= 0; }

void ShieldStatus::attachTo(Robot& target) {
  takeDamageConn_ =
      target.onTakeDamageEvent().subscribe([this](int& incomingDamage) {
        if (incomingDamage <= 0 || shieldPoints_ <= 0) return;

        if (incomingDamage <= shieldPoints_) {
          shieldPoints_ -= incomingDamage;
          incomingDamage = 0;
        } else {
          incomingDamage -= shieldPoints_;
          shieldPoints_ = 0;
        }
      });
}

bool ShieldStatus::tryMergeWith(IStatus& incoming) {
  if (isExpired() || incoming.getId() != getId()) return false;

  const auto& other = static_cast<const ShieldStatus&>(incoming);
  shieldPoints_ += other.shieldPoints_;
  return true;
}