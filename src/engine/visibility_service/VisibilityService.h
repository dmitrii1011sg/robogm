#ifndef ROBOGM_VISIBILITYSERVICE_H
#define ROBOGM_VISIBILITYSERVICE_H

#include "core/geometry/Position.h"
#include "core/map/grid/Grid.h"

class VisibilityService {
 public:
  void updateVisibility(Grid& grid, Position observerPos, int sightRange);
};

#endif  // ROBOGM_VISIBILITYSERVICE_H