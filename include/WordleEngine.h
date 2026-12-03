#pragma once
#include <array>
#include <optional>
#include <string>
#include <vector>
#include "Types.h"
#include "Dictionary.h"

enum class LetterStatus { Absent, Present, Correct };
struct GuessResult {
    std::string word;
    std::array<LetterStatus, WordSize> colors;
    bool won() const;
};

class WordleEngine {
    std::string answer;
    std::vector<GuessResult> history;
public:
    void start(std::string newAnswer);
    static GuessResult evaluate(const std::string& answer, const std::string& guess);
    bool submit(const std::string& guess, const Dictionary& dictionary);
    const auto& getHistory() const { return history; }
    bool won() const;
    std::optional<LetterStatus> getLetterStatus(char letter) const;
    const std::string& getAnswer() const { return answer; }
};
