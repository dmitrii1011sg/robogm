#include "FactoryManager.h"

#include "engine/World.h"

void FactoryManager::updateTurn(World& world) {
  controller_.process(entities_, world);
}

bool FactoryManager::isFactoryAt(Position pos) const {
  for (const auto& factory : entities_) {
    if (factory.occupiesPosition(pos)) return true;
  }
  return false;
}
