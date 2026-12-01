#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

#include "../../cpp/p0557_reverse_words_in_a_string_iii.cpp"

std::string tokenOracle(const std::string& text) {
    std::istringstream input(text);
    std::string word;
    std::string result;
    while (input >> word) {
        if (!result.empty()) result += ' ';
        result += std::string(word.rbegin(), word.rend());
    }
    return result;
}

int main() {
    Solution solution;
    assert(solution.reverseWords("Let's take LeetCode contest") == "s'teL ekat edoCteeL tsetnoc");
    assert(solution.reverseWords("Mr Ding") == "rM gniD");
    assert(solution.reverseWords("a") == "a");
    assert(solution.reverseWords("ab cd ef") == "ba dc fe");
    assert(solution.reverseWords("a! 9?") == "!a ?9");
    assert(solution.reverseWords("abcd") == "dcba");
    const char alphabet[] = {'a', 'b', ' '};
    int cases = 0;
    int combinations = 1;
    for (int length = 1; length <= 9; ++length) {
        combinations *= 3;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            std::string text(length, 'a');
            int remaining = encoding;
            for (char& character : text) {
                character = alphabet[remaining % 3];
                remaining /= 3;
            }
            if (text.front() == ' ' || text.back() == ' ' || text.find("  ") != std::string::npos) continue;
            assert(solution.reverseWords(text) == tokenOracle(text));
            ++cases;
        }
    }
    assert(cases == 7722);
    std::string longWord(50000, '!');
    for (int index = 0; index < 50000; ++index) longWord[index] = static_cast<char>(33 + index % 94);
    assert(solution.reverseWords(longWord) == tokenOracle(longWord));
    std::string manyWords;
    for (int index = 0; index < 25000; ++index) {
        if (index != 0) manyWords += ' ';
        manyWords += 'a';
    }
    assert(manyWords.size() == 49999);
    assert(solution.reverseWords(manyWords) == manyWords);
    manyWords += 'b';
    assert(manyWords.size() == 50000);
    assert(solution.reverseWords(manyWords) == tokenOracle(manyWords));
    std::cout << "6 literal, " << cases << " valid exhaustive and 3 large cases passed\n";
}
