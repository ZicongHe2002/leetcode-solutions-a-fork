#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0520_detect_capital.cpp"

bool patternsOracle(const std::string& word) {
    const auto upper = [](char c) { return c >= 'A' && c <= 'Z'; };
    const auto lower = [](char c) { return c >= 'a' && c <= 'z'; };
    return std::all_of(word.begin(), word.end(), upper)
        || std::all_of(word.begin(), word.end(), lower)
        || (upper(word.front()) && std::all_of(word.begin() + 1, word.end(), lower));
}

int main() {
    Solution solution;
    assert(solution.detectCapitalUse("USA"));
    assert(solution.detectCapitalUse("leetcode"));
    assert(solution.detectCapitalUse("Google"));
    assert(!solution.detectCapitalUse("FlaG"));
    assert(solution.detectCapitalUse("a"));
    assert(solution.detectCapitalUse("A"));
    assert(!solution.detectCapitalUse("gOOgle"));
    assert(!solution.detectCapitalUse("mL"));
    const std::string letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    for (char letter : letters) assert(solution.detectCapitalUse(std::string(1, letter)));
    int cases = 0;
    for (int length = 1; length <= 16; ++length) {
        for (int mask = 0; mask < (1 << length); ++mask) {
            std::string word(length, 'a');
            for (int index = 0; index < length; ++index) {
                word[index] = static_cast<char>(((mask >> index) & 1 ? 'A' : 'a') + index);
            }
            assert(solution.detectCapitalUse(word) == patternsOracle(word));
            ++cases;
        }
    }
    assert(cases == 131070);
    assert(solution.detectCapitalUse(std::string(100, 'A')));
    assert(solution.detectCapitalUse(std::string(100, 'z')));
    std::string word(100, 'a');
    word.front() = 'Z';
    assert(solution.detectCapitalUse(word));
    word.back() = 'Z';
    assert(!solution.detectCapitalUse(word));
    word.front() = 'a';
    assert(!solution.detectCapitalUse(word));
    std::cout << "8 literal, 52 singleton, " << cases
              << " case-pattern and 5 maximum-length cases passed\n";
}
