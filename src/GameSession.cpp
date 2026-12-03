#include "GameSession.h"

GameSession::GameSession(unsigned seed)
    : board(seed), rng(seed ^ 0x9e3779b9u),
      difficulty(makeDifficulty(Difficulty::Easy)) {}

void GameSession::start(Difficulty mode) {
    difficulty = makeDifficulty(mode);
    snake.reset();
    board.reset(snake);
    wordle.start(dictionary.randomAnswer(rng));
    collected.clear();
    invalidCount = 0;
    message = "Collect five letters.";
    state = GameState::Playing;
}

void GameSession::toMenu() { state = GameState::Menu; }

void GameSession::steer(Direction d) {
    if (state == GameState::Playing) snake.changeDirection(d);
}

void GameSession::togglePause() {
    if (state == GameState::Playing) state = GameState::Paused;
    else if (state == GameState::Paused) state = GameState::Playing;
}

void GameSession::tick() {
    if (state != GameState::Playing) return;
    const Position next = snake.nextHead();
    const Item* item = board.at(next);
    const bool eatsItem = item != nullptr;
    if (!Board::inBounds(next) || snake.wouldHitSelf(eatsItem)) {
        state = GameState::Lost;
        message = "Collision! Game over.";
        return;
    }
    if (eatsItem) snake.grow(1);
    snake.move();
    const auto effect = board.collect(next);
    if (effect) {
        if (effect->kind == ItemKind::Refresh) {
            board.refresh(snake);
            message = "Letter pool refreshed!";
        } else if (effect->kind == ItemKind::Undo) {
            if (!collected.empty()) {
                collected.pop_back();
                message = "Last letter removed!";
            } else {
                message = "No letter to undo.";
            }
        } else if (collected.size() < WordSize) {
            collected += effect->letter;
            message = "Collect five letters.";
            if (collected.size() == WordSize) {
                submit();
            }
        }
    }
    board.replenish(snake);
}

void GameSession::submit() {
    if (state != GameState::Playing || collected.size() != WordSize) return;
    if (!wordle.submit(collected, dictionary)) {
        ++invalidCount;
        difficulty->applyPenalty(snake);
        message = "NOT A WORD! Penalty applied.";
    } else if (wordle.won()) {
        state = GameState::Won;
        message = "You solved the word!";
        collected.clear();
        return;
    } else {
        message = "Use the clues for your next guess.";
    }
    collected.clear();
    state = GameState::Playing;
}
