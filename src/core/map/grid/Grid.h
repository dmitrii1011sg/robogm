#ifndef ROBOGM_GRID_H
#define ROBOGM_GRID_H

#include <vector>

#include "core/geometry/Position.h"
#include "core/map/cell/Cell.h"

class Grid {
 private:
  int width_;
  int height_;
  std::vector<Cell> cells_;

  int getIndex(Position pos) const { return pos.getY() * width_ + pos.getX(); }

 public:
  Grid(int width, int height);

  int getWidth() const { return width_; }
  int getHeight() const { return height_; }

  bool isValidPosition(Position pos) const;
  Cell& getCell(Position pos);
  const Cell& getCell(Position pos) const;
};

#endif  // ROBOGM_GRID_H