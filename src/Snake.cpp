#include "Snake.h"
#include <algorithm>
#include <iterator>

Snake::Snake() { reset(); }

void Snake::reset() {
    body = {{5, 10}, {4, 10}, {3, 10}};
    direction = nextDirection = Direction::Right;
    turned = false;
    pendingGrowth = 0;
    speed = 6.0;
}

bool Snake::changeDirection(Direction next) {
    const bool opposite =
        (direction == Direction::Up && next == Direction::Down) ||
        (direction == Direction::Down && next == Direction::Up) ||
        (direction == Direction::Left && next == Direction::Right) ||
        (direction == Direction::Right && next == Direction::Left);
    if (turned || opposite || next == direction) return false;
    nextDirection = next;
    turned = true;
    return true;
}

Position Snake::nextHead() const {
    Position p = body.front();
    switch (nextDirection) {
        case Direction::Up:    --p.y; break;
        case Direction::Down:  ++p.y; break;
        case Direction::Left:  --p.x; break;
        case Direction::Right: ++p.x; break;
    }
    return p;
}

bool Snake::wouldHitSelf(bool extraGrowth) const {
    // Moving into the departing tail is legal when not growing.
    const auto end = (pendingGrowth > 0 || extraGrowth)
        ? body.end() : std::prev(body.end());
    return std::find(body.begin(), end, nextHead()) != end;
}

void Snake::move() {
    body.push_front(nextHead());
    if (pendingGrowth > 0) --pendingGrowth;
    else body.pop_back();
    direction = nextDirection;
    turned = false;
}

void Snake::grow(int amount) {
    if (amount > 0) pendingGrowth += amount;
}

void Snake::increaseSpeed(double amount) {
    speed = std::clamp(speed + amount, 1.0, 18.0);
}

bool Snake::occupies(Position pos) const {
    return std::find(body.begin(), body.end(), pos) != body.end();
}
