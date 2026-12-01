#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "../../cpp/p0500_keyboard_row.cpp"

std::vector<std::string> allowedRowsOracle(const std::vector<std::string>& words) {
    const std::string allowed[] = {
        "qwertyuiopQWERTYUIOP", "asdfghjklASDFGHJKL", "zxcvbnmZXCVBNM"
    };
    std::vector<std::string> result;
    for (const auto& word : words) {
        for (const auto& row : allowed) {
            if (word.find_first_not_of(row) == std::string::npos) {
                result.push_back(word);
                break;
            }
        }
    }
    return result;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<std::string> words,
                            const std::vector<std::string>& expected) {
        const auto original = words;
        assert(solution.findWords(words) == expected);
        assert(words == original);
    };
    expect({"Hello", "Alaska", "Dad", "Peace"}, {"Alaska", "Dad"});
    expect({"omk"}, {});
    expect({"adsdf", "sfd"}, {"adsdf", "sfd"});
    expect({"TYPE", "aSdF", "zXcV"}, {"TYPE", "aSdF", "zXcV"});
    expect({"Dad", "Dad", "dAD", "qAa"}, {"Dad", "Dad", "dAD"});
    expect({"A", "q", "M", "aaaaQ"}, {"A", "q", "M"});

    const std::string letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int cases = 0;
    for (char first : letters) {
        const std::vector<std::string> one{std::string(1, first)};
        expect(one, one);
        ++cases;
        for (char second : letters) {
            const std::vector<std::string> words{std::string{first, second}};
            expect(words, allowedRowsOracle(words));
            ++cases;
        }
    }
    for (char a = 'a'; a <= 'z'; ++a) {
        for (char b = 'a'; b <= 'z'; ++b) {
            for (char c = 'a'; c <= 'z'; ++c) {
                const std::vector<std::string> words{std::string{a, b, c}};
                expect(words, allowedRowsOracle(words));
                ++cases;
            }
        }
    }
    assert(cases == 20332);
    std::vector<std::string> large;
    for (int index = 0; index < 20; ++index) {
        std::string word(100, index % 2 == 0 ? 'Q' : 'a');
        if (index % 3 == 0) word.back() = 'Z';
        large.push_back(word);
    }
    expect(large, allowedRowsOracle(large));
    std::cout << "6 literal batches, " << cases << " alphabet cases and 1 maximum batch passed\n";
}
