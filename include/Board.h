#pragma once
#include <memory>
#include <optional>
#include <random>
#include <vector>
#include "Item.h"
#include "Snake.h"

class Board {
    std::vector<std::unique_ptr<Item>> items;
    std::mt19937 rng;
    std::optional<Position> lastCollected;
    std::optional<Position> randomEmpty(const Snake& snake);
    void spawnRefresh(const Snake& snake);
    void spawnUndo(const Snake& snake);
    void spawnLetter(const Snake& snake);
public:
    explicit Board(unsigned seed = std::random_device{}()) : rng(seed) {}
    static bool inBounds(Position p);
    const Item* at(Position p) const;
    std::optional<ItemEffect> collect(Position p);
    void replenish(const Snake& snake);
    void reset(const Snake& snake);
    void refresh(const Snake& snake);
    bool inSpawnExclusion(Position p) const;
    const auto& getItems() const { return items; }
};
