#include "Cell.h"

#include <random>
#include <stdexcept>

Cell::Cell(bool walkable, int movementCost, CellVisibility visibility)
    : walkable_(walkable),
      movementCost_(movementCost),
      visibility_(visibility) {
  if (movementCost_ < 1) {
    throw std::invalid_argument("movementCost should be >= 1");
  }
}

void Cell::setMovementCost(int cost) {
  if (cost < 1) {
    throw std::invalid_argument("movementCost should be >= 1");
  }

  movementCost_ = cost;
}

std::shared_ptr<IStatus> Cell::takeRandomStatus() {
  if (statuses_.empty()) return nullptr;

  static std::mt19937 rng(std::random_device{}());
  std::uniform_int_distribution<size_t> dist(0, statuses_.size() - 1);
  const size_t index = dist(rng);

  auto chosenStatus = statuses_[index];
  statuses_.erase(statuses_.begin() + index);
  return chosenStatus;
}