#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>

#include "../../cpp/p0709_to_lower_case.cpp"

std::string reference(std::string s) {
    const std::string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const std::string lower = "abcdefghijklmnopqrstuvwxyz";
    for (char& c : s) {
        const auto index = upper.find(c);
        if (index != std::string::npos) c = lower[index];
    }
    return s;
}

void check(std::string input, const std::string& expected) {
    const auto original = input;
    Solution solution;
    const auto actual = solution.toLowerCase(input);
    assert(actual == expected);
    assert(input == original);
    assert(solution.toLowerCase(actual) == actual);
}

int main() {
    check("Hello", "hello");
    check("here", "here");
    check("LOVELY", "lovely");
    check("AZaz09 @[]^_`{}~", "azaz09 @[]^_`{}~");
    check(" ", " ");
    check("A", "a");
    check(std::string(100, 'Z'), std::string(100, 'z'));
    check("ABCDEFGHIJKLMNOPQRSTUVWXYZ", "abcdefghijklmnopqrstuvwxyz");
    std::string all;
    for (int first = 32; first <= 126; ++first) {
        const std::string single(1, static_cast<char>(first));
        all += single;
        check(single, reference(single));
        for (int second = 32; second <= 126; ++second) {
            const std::string pair = single + static_cast<char>(second);
            check(pair, reference(pair));
        }
    }
    check(all, reference(all));
    std::uint32_t seed = 20261201u;
    for (int sample = 0; sample < 1000; ++sample) {
        std::string input;
        for (int i = 0; i <= sample % 100; ++i) {
            seed = seed * 1664525u + 1013904223u;
            input += static_cast<char>(32 + seed % 95);
        }
        check(input, reference(input));
    }
    std::cout << "8 literal cases, 95 printable bytes, 9025 pairs, full printable string and 1000 generated strings passed\n";
}
