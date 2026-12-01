#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "../../cpp/p0344_reverse_string.cpp"

void check(const std::vector<char>& input) {
    std::vector<char> actual = input;
    const std::vector<char> expected(input.rbegin(),input.rend());
    Solution solution;
    solution.reverseString(actual);
    assert(actual == expected);
    solution.reverseString(actual);
    assert(actual == input);
}

int main() {
    Solution solution;
    const std::vector<std::pair<std::string,std::string>> literals{
        {"hello","olleh"}, {"Hannah","hannaH"}, {"a","a"}, {"ab","ba"},
        {"abc","cba"}, {"aaaa","aaaa"}, {"a A!?","?!A a"}
    };
    for (const auto& item : literals) {
        std::vector<char> actual(item.first.begin(),item.first.end());
        solution.reverseString(actual);
        assert(std::string(actual.begin(),actual.end()) == item.second);
    }
    const std::string alphabet = "aB ";
    int combinations = 1;
    int exhaustive = 0;
    for (int length = 1; length <= 9; ++length) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            std::vector<char> input(length);
            int digits = code;
            for (char& c : input) { c = alphabet[digits%3]; digits /= 3; }
            check(input);
            ++exhaustive;
        }
    }
    assert(exhaustive == 29523);
    for (int c = 32; c <= 126; ++c) check({static_cast<char>(c)});
    std::vector<char> maximum(100000);
    for (int i = 0; i < 100000; ++i) maximum[i] = static_cast<char>(32+i%95);
    check(maximum);
    std::cout << "7 literal reversals, 29523 exhaustive strings, 95 printable singletons and a 100000-character input passed\n";
}
