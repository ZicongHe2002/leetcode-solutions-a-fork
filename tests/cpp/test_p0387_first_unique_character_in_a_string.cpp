#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0387_first_unique_character_in_a_string.cpp"

int positionOracle(const std::string& text) {
    for (int index = 0; index < static_cast<int>(text.size()); ++index) {
        bool repeated = false;
        for (int other = 0; other < static_cast<int>(text.size()); ++other) {
            if (other != index && text[other] == text[index]) repeated = true;
        }
        if (!repeated) return index;
    }
    return -1;
}

int main() {
    Solution solution;
    const auto expect = [&](const std::string& text, int expected) {
        assert(solution.firstUniqChar(text) == expected);
    };
    expect("leetcode", 0);
    expect("loveleetcode", 2);
    expect("aabb", -1);
    expect("z", 0);
    expect("swiss", 1);
    expect("zabc", 0);
    expect("abac", 1);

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
            expect(text, positionOracle(text));
            ++exhaustive;
        }
    }
    assert(exhaustive == 9840);

    expect(std::string(100000, 'a'), -1);
    expect(std::string(99999, 'a') + "z", 99999);
    expect("z" + std::string(99999, 'a'), 0);
    expect(std::string(49999, 'a') + "bc" + std::string(49999, 'a'), 49999);
    std::string alphabet;
    for (int index = 0; index < 100000; ++index) {
        alphabet.push_back(static_cast<char>('a' + index % 26));
    }
    expect(alphabet, -1);
    std::cout << "7 literal, " << exhaustive
              << " pairwise-position and 5 maximum-length cases passed\n";
}
