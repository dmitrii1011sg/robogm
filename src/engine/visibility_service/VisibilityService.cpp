#include "VisibilityService.h"

#include <cmath>

// todo raycasting

void VisibilityService::updateVisibility(Grid& grid, Position observerPos,
                                         int sightRange) {
  const int width = grid.getWidth();
  const int height = grid.getHeight();

  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      Position pos(x, y);
      Cell& cell = grid.getCell(pos);

      if (cell.getVisibility() == CellVisibility::Visible) {
        cell.setVisibility(CellVisibility::Explored);
      }
    }
  }

  const int minX = std::max(0, observerPos.getX() - sightRange);
  const int maxX = std::min(width - 1, observerPos.getX() + sightRange);
  const int minY = std::max(0, observerPos.getY() - sightRange);
  const int maxY = std::min(height - 1, observerPos.getY() + sightRange);

  const int sightRangeSq = sightRange * sightRange;

  for (int y = minY; y <= maxY; ++y) {
    const int dy = y - observerPos.getY();
    const int dySq = dy * dy;

    for (int x = minX; x <= maxX; ++x) {
      const int dx = x - observerPos.getX();

      if (dx * dx + dySq <= sightRangeSq) {
        grid.getCell(Position(x, y)).setVisibility(CellVisibility::Visible);
      }
    }
  }
}
