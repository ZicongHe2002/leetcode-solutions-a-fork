#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0680_valid_palindrome_ii.cpp"

bool deletionOracle(const std::string& text) {
    if (std::equal(text.begin(), text.end(), text.rbegin())) return true;
    for (std::size_t erased = 0; erased < text.size(); ++erased) {
        std::string candidate = text;
        candidate.erase(erased, 1);
        if (std::equal(candidate.begin(), candidate.end(), candidate.rbegin())) return true;
    }
    return false;
}

int main() {
    Solution solution;
    const auto expect = [&](const std::string& text, bool expected) {
        assert(solution.validPalindrome(text) == expected);
    };
    expect("a", true);
    expect("aba", true);
    expect("abca", true);
    expect("abc", false);
    expect("ab", true);
    expect("deeee", true);
    expect("eeeed", true);
    expect("abccbxa", true);
    expect("axbccba", true);
    expect("abcda", false);
    int cases = 0;
    int combinations = 1;
    for (int length = 1; length <= 9; ++length) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int remaining = code;
            std::string text(length, 'a');
            for (char& letter : text) {
                letter = static_cast<char>('a' + remaining % 3);
                remaining /= 3;
            }
            expect(text, deletionOracle(text));
            ++cases;
        }
    }
    assert(cases == 29523);
    expect(std::string(100000, 'a'), true);
    expect(std::string(99999, 'a') + 'b', true);
    expect('b' + std::string(99998, 'a') + 'c', false);
    std::string alternating;
    for (int i = 0; i < 50000; ++i) alternating += "ab";
    expect(alternating, true);
    std::cout << "10 literal, " << cases << " deletion-oracle and 4 maximum-length cases passed\n";
}
