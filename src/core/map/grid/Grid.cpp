#include "Grid.h"

#include <stdexcept>
#include <string>

Grid::Grid(int width, int height) : width_(width), height_(height) {
  if (width < 1 || height < 1) {
    throw std::invalid_argument("Grid dimensions must be at least 1x1.");
  }

  cells_.resize(width_ * height_, Cell(true, 1, CellVisibility::Hidden));
}

bool Grid::isValidPosition(Position pos) const {
  const int x = pos.getX();
  const int y = pos.getY();
  return x >= 0 && x < width_ && y >= 0 && y < height_;
}

Cell& Grid::getCell(Position pos) {
  if (!isValidPosition(pos)) {
    throw std::out_of_range("Grid::getCell out of bounds at position (" +
                            std::to_string(pos.getX()) + ", " +
                            std::to_string(pos.getY()) + ")");
  }
  return cells_[getIndex(pos)];
}

const Cell& Grid::getCell(Position pos) const {
  if (!isValidPosition(pos)) {
    throw std::out_of_range("Grid::getCell out of bounds at position (" +
                            std::to_string(pos.getX()) + ", " +
                            std::to_string(pos.getY()) + ")");
  }
  return cells_[getIndex(pos)];
}
