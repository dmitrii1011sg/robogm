#ifndef ROBOGM_CASTCONTEXT_H
#define ROBOGM_CASTCONTEXT_H

#include "core/geometry/Position.h"

class World;
class Robot;

struct CastContext {
  World& world;
  Robot& caster;
  Position targetPos;
};

#endif  // ROBOGM_CASTCONTEXT_H