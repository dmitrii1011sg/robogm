#ifndef ROBOGM_TURNMANAGER_H
#define ROBOGM_TURNMANAGER_H

class TurnManager {
 private:
  int turnNumber_ = 1;

 public:
  int getTurnNumber() const { return turnNumber_; }
  void nextTurn() { ++turnNumber_; }
};

#endif  // ROBOGM_TURNMANAGER_H