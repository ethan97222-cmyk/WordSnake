#pragma once
#include <string>
#include <unordered_set>
#include <vector>
#include <random>

class Dictionary {
    std::unordered_set<std::string> valid;
    std::vector<std::string> answers;
public:
    Dictionary();
    // Optional extension: whitespace-separated five-letter ASCII words.
    void loadExtraWords(const std::string& path);
    bool isValidWord(const std::string& word) const;
    std::string randomAnswer(std::mt19937& rng) const;
};
