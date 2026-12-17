#ifndef ROBOGM_STATS_H
#define ROBOGM_STATS_H

class Stats {
 private:
  int hp_;
  int maxHp_;
  int attack_;
  int energy_;
  int maxEnergy_;
  int exp_;
  int expToNextRank_;
  int rank_;
  int speed_;
  int currentMP_;
  int sightRange_;

 public:
  Stats(int maxHp, int attack, int maxEnergy, int speed = 2, int sightRange = 3,
        int expToNextRank = 100);
  Stats(int hp, int maxHp, int attack, int energy, int maxEnergy, int exp,
        int expToNextRank, int rank, int speed, int currentMP, int sightRange);

  int getHp() const { return hp_; }
  int getMaxHp() const { return maxHp_; }
  int getAttack() const { return attack_; }
  int getEnergy() const { return energy_; }
  int getMaxEnergy() const { return maxEnergy_; }
  int getExp() const { return exp_; }
  int getExpToNextRank() const { return expToNextRank_; }
  int getRank() const { return rank_; }
  int getSpeed() const { return speed_; }
  int getCurrentMP() const { return currentMP_; }
  int getSightRange() const { return sightRange_; }

  void setAttack(int newAttack);
  void setSpeed(int newSpeed);
  void setSightRange(int newSightRange);

  bool isAlive() const { return hp_ > 0; }

  void takeDamage(int amount);
  void heal(int amount);

  bool consumeEnergy(int amount);
  void restoreEnergy(int amount);
  void restoreAllEnergy();

  bool consumeMP(int cost);
  void restoreAllMP();

  bool addExp(int amount);
  void applyRankUpBonus(int hpBonus, int attackBonus, int energyBonus);
};

#endif  // ROBOGM_STATS_H