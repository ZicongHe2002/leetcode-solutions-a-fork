#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0389_find_the_difference.cpp"

int main() {
    Solution solution;
    const auto expect = [&](const std::string& source, const std::string& target, char extra) {
        assert(solution.findTheDifference(source, target) == extra);
    };
    expect("abcd", "abcde", 'e');
    expect("", "y", 'y');
    expect("a", "aa", 'a');
    expect("ae", "aea", 'a');
    expect("ab", "baa", 'a');
    expect("aab", "baab", 'b');

    int generated = 0;
    int combinations = 1;
    for (int length = 0; length <= 6; ++length) {
        if (length > 0) combinations *= 3;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            int remaining = encoding;
            std::string source(length, 'a');
            for (char& character : source) {
                character = static_cast<char>('a' + remaining % 3);
                remaining /= 3;
            }
            for (char extra = 'a'; extra <= 'z'; ++extra) {
                std::string target = source;
                target.insert(target.begin() + encoding % (length + 1), extra);
                std::reverse(target.begin(), target.end());
                expect(source, target, extra);
                ++generated;
            }
        }
    }
    assert(generated == 28418);

    expect(std::string(1000, 'a'), std::string(1000, 'a') + "z", 'z');
    expect(std::string(1000, 'a'), std::string(1001, 'a'), 'a');
    std::string alphabet;
    for (int index = 0; index < 1000; ++index) {
        alphabet.push_back(static_cast<char>('a' + index % 26));
    }
    std::string target = alphabet + "m";
    std::reverse(target.begin(), target.end());
    expect(alphabet, target, 'm');
    std::cout << "6 literal, " << generated
              << " constructed-pair and 3 maximum-length cases passed\n";
}
