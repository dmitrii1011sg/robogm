#include "Position.h"

#include <cstdlib>

int Position::distanceTo(Position other) const {
  return std::abs(other.x_ - x_) + std::abs(other.y_ - y_);
}
