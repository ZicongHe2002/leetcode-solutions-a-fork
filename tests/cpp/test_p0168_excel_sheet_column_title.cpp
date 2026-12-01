#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "../../cpp/p0168_excel_sheet_column_title.cpp"

std::int64_t decode(const std::string& title) {
    const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    assert(!title.empty() && title.size() <= 7);
    std::int64_t result = 0;
    for (char letter : title) {
        const auto position = alphabet.find(letter);
        assert(position != std::string::npos);
        result = result * 26 + static_cast<int>(position) + 1;
    }
    return result;
}

void check(Solution& solution, int number, const std::string& expected) {
    assert(decode(expected) == number);
    const auto actual = solution.convertToTitle(number);
    assert(actual == expected && decode(actual) == number);
}

int main() {
    Solution solution;
    const std::vector<std::pair<int, std::string>> literals{
        {1,"A"}, {26,"Z"}, {27,"AA"}, {28,"AB"}, {52,"AZ"}, {53,"BA"},
        {701,"ZY"}, {702,"ZZ"}, {703,"AAA"}, {16384,"XFD"}, {2147483647,"FXSHRXW"}
    };
    for (const auto& item : literals) check(solution, item.first, item.second);
    const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int cases = 0, combinations = 26;
    for (int length = 1; length <= 3; ++length, combinations *= 26) {
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::string title(length, 'A');
            for (char& letter : title) { letter = alphabet[encoded % 26]; encoded /= 26; }
            check(solution, static_cast<int>(decode(title)), title);
            ++cases;
        }
    }
    assert(cases == 18278);
    std::mt19937 rng(168);
    std::uniform_int_distribution<int> numbers(1, std::numeric_limits<std::int32_t>::max());
    for (int i = 0; i < 5000; ++i) {
        const int number = numbers(rng);
        assert(decode(solution.convertToTitle(number)) == number);
    }
    std::cout << "18278 exhaustive titles, 11 literals and 5000 seeded full-range numbers passed\n";
}
