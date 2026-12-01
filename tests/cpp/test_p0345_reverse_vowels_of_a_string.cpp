#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "../../cpp/p0345_reverse_vowels_of_a_string.cpp"

const std::string vowels = "aeiouAEIOU";

std::string oracle(std::string input) {
    std::string selected;
    for (char c : input) if (vowels.find(c) != std::string::npos) selected += c;
    std::reverse(selected.begin(),selected.end());
    std::size_t next = 0;
    for (char& c : input) if (vowels.find(c) != std::string::npos) c = selected[next++];
    return input;
}

void check(const std::string& input) {
    Solution solution;
    const std::string result = solution.reverseVowels(input);
    assert(result == oracle(input));
    assert(result.size() == input.size());
    for (std::size_t i = 0; i < input.size(); ++i)
        if (vowels.find(input[i]) == std::string::npos) assert(result[i] == input[i]);
    assert(solution.reverseVowels(result) == input);
}

int main() {
    Solution solution;
    const std::vector<std::pair<std::string,std::string>> cases{
        {"hello","holle"}, {"leetcode","leotcede"}, {"IceCreAm","AceCreIm"},
        {"aA","Aa"}, {"bcdf","bcdf"}, {"aAeEiIoOuU","UuOoIiEeAa"},
        {"a.b,E!","E.b,a!"}, {"A","A"}, {"yY","yY"}
    };
    for (const auto& item : cases) assert(solution.reverseVowels(item.first) == item.second);
    const std::string alphabet = "aE!x";
    int combinations = 1;
    int exhaustive = 0;
    for (int length = 1; length <= 8; ++length) {
        combinations *= 4;
        for (int code = 0; code < combinations; ++code) {
            int digits = code;
            std::string input(length,' ');
            for (char& c : input) { c = alphabet[digits%4]; digits /= 4; }
            check(input);
            ++exhaustive;
        }
    }
    assert(exhaustive == 87380);
    for (char a : vowels) for (char b : vowels) check(std::string("B") + a + b + '!');
    const std::string cycle = "aeiouAEIOUbc!? ";
    std::string maximum(300000,' ');
    for (std::size_t i = 0; i < maximum.size(); ++i) maximum[i] = cycle[i%cycle.size()];
    check(maximum);
    std::cout << "9 literal cases, 87380 exhaustive strings, 100 vowel pairs and a 300000-character input passed\n";
}
