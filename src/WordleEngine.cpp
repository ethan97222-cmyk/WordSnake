#include "WordleEngine.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

bool GuessResult::won() const {
    return std::all_of(colors.begin(), colors.end(),
        [](LetterStatus s) { return s == LetterStatus::Correct; });
}

void WordleEngine::start(std::string newAnswer) {
    answer = std::move(newAnswer);
    history.clear();
}

GuessResult WordleEngine::evaluate(const std::string& answer, const std::string& guess) {
    auto valid = [](const std::string& w) {
        return w.size() == WordSize && std::all_of(w.begin(), w.end(),
            [](char c) { return c >= 'A' && c <= 'Z'; });
    };
    if (!valid(answer) || !valid(guess))
        throw std::invalid_argument("Expected two uppercase five-letter words");
    GuessResult result{guess, {}};
    std::array<int, 26> remaining{};
    // Pass 1: green positions consume letters first.
    for (int i = 0; i < WordSize; ++i) {
        if (answer[i] == guess[i]) result.colors[i] = LetterStatus::Correct;
        else ++remaining[answer[i] - 'A'];
    }
    // Pass 2: match remaining occurrences once each.
    for (int i = 0; i < WordSize; ++i) {
        if (result.colors[i] == LetterStatus::Correct) continue;
        int& count = remaining[guess[i] - 'A'];
        if (count > 0) {
            result.colors[i] = LetterStatus::Present;
            --count;
        }
    }
    return result;
}

bool WordleEngine::submit(const std::string& guess, const Dictionary& dictionary) {
    if (!dictionary.isValidWord(guess) || won()) return false;
    history.push_back(evaluate(answer, guess));
    return true;
}

bool WordleEngine::won() const {
    return !history.empty() && history.back().won();
}

// Keep the strongest historical clue: green > yellow > gray.
// A gray duplicate must never erase evidence that a letter is in the answer.
std::optional<LetterStatus> WordleEngine::getLetterStatus(char letter) const {
    std::optional<LetterStatus> best;
    for (const auto& guess : history)
        for (int i = 0; i < WordSize; ++i)
            if (guess.word[i] == letter && (!best || guess.colors[i] > *best))
                best = guess.colors[i];
    return best;
}
