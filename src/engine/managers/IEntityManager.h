#ifndef ROBOGM_IENTITYMANAGER_H
#define ROBOGM_IENTITYMANAGER_H

class World;

class IEntityManager {
 public:
  virtual ~IEntityManager() = default;
  virtual void updateTurn(World& world) = 0;
  virtual void cleanUp() = 0;
};

#endif  // ROBOGM_IENTITYMANAGER_H
