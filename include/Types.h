#pragma once

struct Position {
    int x, y;
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

enum class Direction { Up, Down, Left, Right };
enum class Difficulty { Easy, Medium, Hard };
enum class GameState { Menu, Playing, Paused, Won, Lost };

inline constexpr int GridSize = 20;
inline constexpr int WordSize = 5;
inline constexpr int PoolSize = 12;
