#ifndef ROBOGM_POSITION_H
#define ROBOGM_POSITION_H

class Position {
 private:
  int x_ = 0;
  int y_ = 0;

 public:
  constexpr Position() = default;
  constexpr Position(int x, int y) : x_(x), y_(y) {}

  constexpr int getX() const { return x_; }
  constexpr int getY() const { return y_; }

  constexpr Position translated(int dx, int dy) const {
    return {x_ + dx, y_ + dy};
  }

  int distanceTo(Position other) const;

  constexpr bool operator==(const Position& other) const = default;
};

#endif  // ROBOGM_POSITION_H