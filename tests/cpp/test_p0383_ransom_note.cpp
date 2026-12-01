#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "../../cpp/p0383_ransom_note.cpp"

bool matchingOracle(const std::string& note, std::string magazine) {
    for (char character : note) {
        const auto position = magazine.find(character);
        if (position == std::string::npos) return false;
        magazine.erase(position, 1);
    }
    return true;
}

int main() {
    Solution solution;
    const auto expect = [&](const std::string& note, const std::string& magazine, bool expected) {
        assert(solution.canConstruct(note, magazine) == expected);
    };
    expect("aa", "aab", true);
    expect("a", "b", false);
    expect("aa", "ab", false);
    expect("abc", "cba", true);
    expect("aab", "bbaa", true);
    expect("aab", "abb", false);
    expect("z", "z", true);
    expect("abcd", "abc", false);

    std::vector<std::string> strings;
    int combinations = 1;
    for (int length = 1; length <= 4; ++length) {
        combinations *= 3;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            int remaining = encoding;
            std::string text(length, 'a');
            for (char& character : text) {
                character = static_cast<char>('a' + remaining % 3);
                remaining /= 3;
            }
            strings.push_back(text);
        }
    }
    int pairs = 0;
    for (const auto& note : strings) {
        for (const auto& magazine : strings) {
            expect(note, magazine, matchingOracle(note, magazine));
            ++pairs;
        }
    }
    assert(pairs == 14400);

    const std::string full(100000, 'a');
    expect(full, full, true);
    expect("a", full, true);
    expect(full, std::string(99999, 'a'), false);
    expect(std::string(99999, 'a') + "z", full, false);
    std::string alphabet;
    for (int index = 0; index < 100000; ++index) {
        alphabet.push_back(static_cast<char>('a' + index % 26));
    }
    std::string reversed = alphabet;
    std::reverse(reversed.begin(), reversed.end());
    expect(alphabet, reversed, true);
    std::cout << "8 literal, " << pairs
              << " occurrence-matching and 5 large boundary cases passed\n";
}
