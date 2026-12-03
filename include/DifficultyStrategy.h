#pragma once
#include <memory>
#include "Snake.h"

class DifficultyStrategy {
public:
    virtual ~DifficultyStrategy() = default;
    virtual void applyPenalty(Snake& snake) const = 0;
    virtual const char* name() const = 0;
};

class EasyMode final : public DifficultyStrategy {
public:
    void applyPenalty(Snake& s) const override { s.grow(3); }
    const char* name() const override { return "EASY"; }
};

class MediumMode final : public DifficultyStrategy {
public:
    void applyPenalty(Snake& s) const override { s.increaseSpeed(0.5); }
    const char* name() const override { return "MEDIUM"; }
};

class HardMode final : public DifficultyStrategy {
public:
    void applyPenalty(Snake& s) const override {
        s.grow(3);
        s.increaseSpeed(0.5);
    }
    const char* name() const override { return "HARD"; }
};

inline std::unique_ptr<DifficultyStrategy> makeDifficulty(Difficulty d) {
    switch (d) {
        case Difficulty::Medium: return std::make_unique<MediumMode>();
        case Difficulty::Hard: return std::make_unique<HardMode>();
        default: return std::make_unique<EasyMode>();
    }
}
