#pragma once
#include "Types.h"

enum class ItemKind { Letter, Refresh, Undo };
struct ItemEffect {
    ItemKind kind;
    char letter = '\0';
};

class Item {
    Position position;
public:
    explicit Item(Position p) : position(p) {}
    virtual ~Item() = default;
    Position getPosition() const { return position; }
    virtual ItemEffect onCollect() const = 0;
};

class LetterTile final : public Item {
    char letter;
public:
    LetterTile(Position p, char ch) : Item(p), letter(ch) {}
    ItemEffect onCollect() const override { return {ItemKind::Letter, letter}; }
};

class RefreshItem final : public Item {
public:
    explicit RefreshItem(Position p) : Item(p) {}
    ItemEffect onCollect() const override { return {ItemKind::Refresh, '\0'}; }
};

class UndoItem final : public Item {
public:
    explicit UndoItem(Position p) : Item(p) {}
    ItemEffect onCollect() const override { return {ItemKind::Undo}; }
};
