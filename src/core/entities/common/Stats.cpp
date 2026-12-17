#include "Stats.h"

#include <algorithm>
#include <stdexcept>

Stats::Stats(int maxHp, int attack, int maxEnergy, int speed, int sightRange,
             int expToNextRank)
    : hp_(maxHp),
      maxHp_(maxHp),
      attack_(attack),
      energy_(maxEnergy),
      maxEnergy_(maxEnergy),
      exp_(0),
      expToNextRank_(expToNextRank),
      rank_(1),
      speed_(speed),
      currentMP_(speed),
      sightRange_(sightRange) {
  if (maxHp <= 0 || attack < 0 || maxEnergy <= 0 || expToNextRank <= 0 ||
      sightRange <= 0 || speed <= 0) {
    throw std::invalid_argument("Invalid initial Stats invariants");
  }
}

Stats::Stats(int hp, int maxHp, int attack, int energy, int maxEnergy, int exp,
             int expToNextRank, int rank, int speed, int currentMP,
             int sightRange)
    : hp_(hp),
      maxHp_(maxHp),
      attack_(attack),
      energy_(energy),
      maxEnergy_(maxEnergy),
      exp_(exp),
      expToNextRank_(expToNextRank),
      rank_(rank),
      speed_(speed),
      currentMP_(currentMP),
      sightRange_(sightRange) {
  if (maxHp <= 0 || hp < 0 || hp > maxHp || maxEnergy <= 0 || energy < 0 ||
      energy > maxEnergy || attack < 0 || exp < 0 || expToNextRank <= 0 ||
      rank < 1 || speed <= 0 || currentMP < 0 || currentMP > speed ||
      sightRange <= 0) {
    throw std::invalid_argument("Invalid restored Stats invariants");
  }
}

void Stats::setAttack(int newAttack) {
  if (newAttack < 0) {
    throw std::invalid_argument("Stats::attack_ must be >= 0");
  }
  attack_ = newAttack;
}

void Stats::setSpeed(int newSpeed) {
  if (newSpeed <= 0) {
    throw std::invalid_argument("Stats::speed_ must be > 0");
  }
  speed_ = newSpeed;
  currentMP_ = std::min(currentMP_, speed_);
}

void Stats::setSightRange(int newSightRange) {
  if (newSightRange <= 0) {
    throw std::invalid_argument("Stats::sightRange_ must be > 0");
  }
  sightRange_ = newSightRange;
}

void Stats::takeDamage(int amount) {
  if (amount <= 0) return;
  hp_ = std::max(hp_ - amount, 0);
}

void Stats::heal(int amount) {
  if (amount <= 0) return;
  hp_ = std::min(hp_ + amount, maxHp_);
}

bool Stats::consumeEnergy(int amount) {
  if (amount < 0 || amount > energy_) {
    return false;
  }
  energy_ -= amount;
  return true;
}

void Stats::restoreEnergy(int amount) {
  if (amount <= 0) return;
  energy_ = std::min(energy_ + amount, maxEnergy_);
}

void Stats::restoreAllEnergy() { energy_ = maxEnergy_; }

bool Stats::addExp(int amount) {
  if (amount > 0) {
    exp_ += amount;
  }
  return exp_ >= expToNextRank_;
}

void Stats::applyRankUpBonus(int hpBonus, int attackBonus, int energyBonus) {
  if (exp_ >= expToNextRank_) {
    exp_ -= expToNextRank_;
    hp_ = std::max(1, hp_ + hpBonus);
    maxHp_ = std::max(1, maxHp_ + hpBonus);
    attack_ = std::max(0, attack_ + attackBonus);
    energy_ = std::max(0, energy_ + energyBonus);
    maxEnergy_ = std::max(1, maxEnergy_ + energyBonus);
    ++rank_;
  }
}

bool Stats::consumeMP(int cost) {
  if (cost < 0 || currentMP_ < cost) {
    return false;
  }
  currentMP_ -= cost;
  return true;
}

void Stats::restoreAllMP() { currentMP_ = speed_; }
