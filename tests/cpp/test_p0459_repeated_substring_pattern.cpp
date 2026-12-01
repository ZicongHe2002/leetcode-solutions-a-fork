#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0459_repeated_substring_pattern.cpp"

bool reconstructionOracle(const std::string& text) {
    const int length = static_cast<int>(text.size());
    for (int width = 1; width * 2 <= length; ++width) {
        if (length % width != 0) continue;
        std::string reconstructed;
        const std::string block = text.substr(0, width);
        for (int copy = 0; copy < length / width; ++copy) reconstructed += block;
        if (reconstructed == text) return true;
    }
    return false;
}

int main() {
    Solution solution;
    const auto expect = [&](const std::string& text, bool expected) {
        assert(solution.repeatedSubstringPattern(text) == expected);
    };
    expect("abab", true);
    expect("aba", false);
    expect("abcabcabcabc", true);
    expect("a", false);
    expect("aa", true);
    expect("abcab", false);
    expect("abacabac", true);
    expect("ababa", false);

    int exhaustive = 0;
    int combinations = 1;
    for (int length = 1; length <= 8; ++length) {
        combinations *= 3;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            int remaining = encoding;
            std::string text(length, 'a');
            for (char& character : text) {
                character = static_cast<char>('a' + remaining % 3);
                remaining /= 3;
            }
            expect(text, reconstructionOracle(text));
            ++exhaustive;
        }
    }
    assert(exhaustive == 9840);

    expect(std::string(10000, 'a'), true);
    std::string alternating;
    for (int index = 0; index < 5000; ++index) alternating += "ab";
    expect(alternating, true);
    expect(std::string(9999, 'a') + "b", false);
    std::string repeated;
    for (int index = 0; index < 1000; ++index) repeated += "abcdefghij";
    expect(repeated, true);
    repeated[1234] = 'z';
    expect(repeated, false);
    std::cout << "8 literal, " << exhaustive
              << " block-reconstruction and 5 maximum-length cases passed\n";
}
