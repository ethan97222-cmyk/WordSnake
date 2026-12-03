#include "Board.h"
#include <algorithm>
#include <array>
#include <string>
#include <cstdlib>

bool Board::inBounds(Position p) {
    return p.x >= 0 && p.x < GridSize && p.y >= 0 && p.y < GridSize;
}

bool Board::inSpawnExclusion(Position p) const {
    return lastCollected &&
        std::abs(p.x-lastCollected->x)<=2 &&
        std::abs(p.y-lastCollected->y)<=2;
}

const Item* Board::at(Position p) const {
    for (const auto& item : items)
        if (item->getPosition() == p) return item.get();
    return nullptr;
}

std::optional<Position> Board::randomEmpty(const Snake& snake) {
    std::vector<Position> empty;
    for (int y = 0; y < GridSize; ++y)
        for (int x = 0; x < GridSize; ++x) {
            Position p{x, y};
            if (!snake.occupies(p) && !at(p) && !inSpawnExclusion(p))
                empty.push_back(p);
        }
    if (empty.empty()) return std::nullopt;
    return empty[std::uniform_int_distribution<std::size_t>(0, empty.size()-1)(rng)];
}

void Board::spawnLetter(const Snake& snake) {
    const auto p = randomEmpty(snake);
    if (!p) return;
    // Keep the visible pool diverse; never require knowing the hidden answer.
    std::array<bool, 26> used{};
    for (const auto& item : items) {
        const auto e = item->onCollect();
        if (e.kind == ItemKind::Letter) used[e.letter-'A'] = true;
    }
    // Every letter has a nonzero chance, with a modest vowel bias.
    const std::string weighted = "ABCDEFGHIJKLMNOPQRSTUVWXYZAEIOUAEIOU";
    std::string available;
    for (char ch : weighted)
        if (!used[ch-'A']) available += ch;
    if (available.empty()) return;
    const char ch = available[std::uniform_int_distribution<std::size_t>(
        0, available.size()-1)(rng)];
    items.push_back(std::make_unique<LetterTile>(*p, ch));
}

void Board::spawnRefresh(const Snake& snake) {
    if (const auto p = randomEmpty(snake))
        items.push_back(std::make_unique<RefreshItem>(*p));
}

void Board::spawnUndo(const Snake& snake) {
    if (const auto p = randomEmpty(snake))
        items.push_back(std::make_unique<UndoItem>(*p));
}

std::optional<ItemEffect> Board::collect(Position p) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if ((*it)->getPosition() == p) {
            const auto effect = (*it)->onCollect();
            items.erase(it);
            lastCollected = p;
            return effect;
        }
    }
    return std::nullopt;
}

void Board::replenish(const Snake& snake) {
    int letters = 0;
    bool hasRefresh = false;
    bool hasUndo = false;
    for (const auto& item : items) {
        if (item->onCollect().kind == ItemKind::Letter) ++letters;
        else if (item->onCollect().kind == ItemKind::Refresh) hasRefresh = true;
        else hasUndo = true;
    }
    if (!hasRefresh) spawnRefresh(snake);
    if (!hasUndo) spawnUndo(snake);
    for (int i = letters; i < PoolSize; ++i) spawnLetter(snake);
}

void Board::refresh(const Snake& snake) {
    // Refresh the letter pool and refresh tile, but leave the undo item in place.
    items.erase(std::remove_if(items.begin(), items.end(),
        [](const auto& item) { return item->onCollect().kind != ItemKind::Undo; }),
        items.end());
    replenish(snake);
}

void Board::reset(const Snake& snake) {
    items.clear();
    lastCollected.reset();
    replenish(snake);
}
