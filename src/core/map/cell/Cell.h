#ifndef ROBOGM_CELL_H
#define ROBOGM_CELL_H

#include <memory>
#include <vector>

#include "core/map/cell/CellVisibility.h"
#include "core/statuses/IStatus.h"

class Cell {
 private:
  bool walkable_;
  int movementCost_;
  CellVisibility visibility_;
  std::vector<std::shared_ptr<IStatus>> statuses_;

 public:
  Cell(bool walkable, int movementCost, CellVisibility visibility);

  bool isWalkable() const { return walkable_; }
  int getMovementCost() const { return movementCost_; }
  CellVisibility getVisibility() const { return visibility_; }
  const std::vector<std::shared_ptr<IStatus>>& getStatuses() const  {
    return statuses_;
  }

  void setWalkable(bool walkable)  { walkable_ = walkable; }
  void setVisibility(CellVisibility vis)  { visibility_ = vis; }
  void setMovementCost(int cost);

  void addStatus(std::shared_ptr<IStatus> status) {
    if (status) {
      statuses_.push_back(std::move(status));
    }
  }

  std::shared_ptr<IStatus> takeRandomStatus();
};

#endif  // ROBOGM_CELL_H