#pragma once
#include "Board.h"
#include "DifficultyStrategy.h"
#include "WordleEngine.h"

// Pure C++ game controller: no SDL dependency.
class GameSession {
    Snake snake;
    Board board;
    Dictionary dictionary;
    WordleEngine wordle;
    std::mt19937 rng;
    std::unique_ptr<DifficultyStrategy> difficulty;
    GameState state = GameState::Menu;
    std::string collected;
    std::string message;
    int invalidCount = 0;
public:
    explicit GameSession(unsigned seed = std::random_device{}());
    void loadWords(const std::string& path) { dictionary.loadExtraWords(path); }
    void start(Difficulty mode);
    void toMenu();
    void steer(Direction d);
    void togglePause();
    void tick();
    void submit();
    GameState getState() const { return state; }
    const Snake& getSnake() const { return snake; }
    const Board& getBoard() const { return board; }
    const WordleEngine& getWordle() const { return wordle; }
    const std::string& getCollected() const { return collected; }
    const std::string& getMessage() const { return message; }
    const char* getDifficulty() const { return difficulty->name(); }
    int getInvalidCount() const { return invalidCount; }
};
