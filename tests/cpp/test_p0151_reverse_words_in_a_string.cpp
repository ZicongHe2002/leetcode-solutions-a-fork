#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../../cpp/p0151_reverse_words_in_a_string.cpp"

std::string tokenOracle(const std::string& text) {
    std::istringstream input(text);
    std::vector<std::string> words;
    for (std::string word; input >> word;) words.push_back(word);
    std::string result;
    for (auto it = words.rbegin(); it != words.rend(); ++it) {
        if (!result.empty()) result += ' ';
        result += *it;
    }
    return result;
}

void check(Solution& solution, std::string text, const std::string& expected) {
    assert(tokenOracle(text) == expected);
    const auto original = text;
    const auto actual = solution.reverseWords(text);
    assert(actual == expected && text == original);
    assert(!actual.empty() && actual.front() != ' ' && actual.back() != ' ');
    assert(actual.find("  ") == std::string::npos);
}

int main() {
    Solution solution;
    check(solution, "the sky is blue", "blue is sky the");
    check(solution, "  hello world  ", "world hello");
    check(solution, "a good   example", "example good a");
    check(solution, "a", "a");
    check(solution, "   a   ", "a");
    check(solution, "  a  b  c ", "c b a");
    check(solution, "42 Foo7 0", "0 Foo7 42");
    check(solution, "abc def", "def abc");
    check(solution, "a  a", "a a");
    const char alphabet[] = {'a','b','0',' '};
    int cases = 0, combinations = 4;
    for (int n = 1; n <= 8; ++n, combinations *= 4) {
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::string text(n, ' ');
            for (char& value : text) { value = alphabet[encoded % 4]; encoded /= 4; }
            if (text.find_first_not_of(' ') == std::string::npos) continue;
            check(solution, text, tokenOracle(text));
            ++cases;
        }
    }
    assert(cases == 87372);
    check(solution, std::string(10000, 'A'), std::string(10000, 'A'));
    check(solution, std::string(4999, ' ') + 'b' + std::string(5000, ' '), "b");
    std::string repeated, expected;
    for (int i = 0; i < 5000; ++i) {
        repeated += "a ";
        if (i > 0) expected += ' ';
        expected += 'a';
    }
    assert(repeated.size() == 10000);
    check(solution, repeated, expected);
    std::string mixed;
    for (int i = 0; i < 1666; ++i) mixed += "ab c0 ";
    mixed += "last";
    assert(mixed.size() == 10000);
    check(solution, mixed, tokenOracle(mixed));
    std::cout << "87372 exhaustive valid strings, 9 literals and 4 length-10000 cases passed; caller input unchanged\n";
}
