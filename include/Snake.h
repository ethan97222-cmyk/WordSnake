#pragma once
#include <deque>
#include "Types.h"

class Snake {
    std::deque<Position> body;
    Direction direction = Direction::Right;
    Direction nextDirection = Direction::Right;
    bool turned = false;
    int pendingGrowth = 0;
    double speed = 6.0;
public:
    Snake();
    void reset();
    bool changeDirection(Direction next);
    Position nextHead() const;
    bool wouldHitSelf(bool extraGrowth = false) const;
    void move();
    void grow(int amount);
    void increaseSpeed(double amount);
    bool occupies(Position pos) const;
    const std::deque<Position>& getBody() const { return body; }
    int getPendingGrowth() const { return pendingGrowth; }
    double getSpeed() const { return speed; }
};
