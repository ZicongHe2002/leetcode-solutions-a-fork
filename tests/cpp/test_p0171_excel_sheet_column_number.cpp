#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "../../cpp/p0171_excel_sheet_column_number.cpp"

std::int64_t positionalOracle(const std::string& title) {
    const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::int64_t result = 0, place = 1;
    for (auto it = title.rbegin(); it != title.rend(); ++it) {
        const auto digit = alphabet.find(*it);
        assert(digit != std::string::npos);
        result += (static_cast<int>(digit) + 1) * place;
        place *= 26;
    }
    return result;
}

void check(Solution& solution, std::string title, int expected) {
    assert(positionalOracle(title) == expected);
    const auto original = title;
    assert(solution.titleToNumber(title) == expected);
    assert(title == original);
}

int main() {
    Solution solution;
    const std::vector<std::pair<std::string, int>> literals{
        {"A",1}, {"Z",26}, {"AA",27}, {"AB",28}, {"AZ",52}, {"BA",53},
        {"ZY",701}, {"ZZ",702}, {"AAA",703}, {"XFD",16384}, {"FXSHRXW",2147483647}
    };
    for (const auto& item : literals) check(solution, item.first, item.second);
    const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int cases = 0, blockStart = 1, combinations = 26;
    for (int length = 1; length <= 4; ++length) {
        for (int rank = 0; rank < combinations; ++rank) {
            int encoded = rank;
            std::string title(length, 'A');
            for (int i = length - 1; i >= 0; --i) {
                title[i] = alphabet[encoded % 26]; encoded /= 26;
            }
            check(solution, title, blockStart + rank);
            ++cases;
        }
        blockStart += combinations;
        combinations *= 26;
    }
    assert(cases == 475254);
    std::mt19937 rng(171);
    std::uniform_int_distribution<int> lengths(1, 7), digits(0, 25);
    int randomCases = 0;
    while (randomCases < 5000) {
        std::string title(lengths(rng), 'A');
        for (char& letter : title) letter = alphabet[digits(rng)];
        const auto expected = positionalOracle(title);
        if (expected > std::numeric_limits<std::int32_t>::max()) continue;
        check(solution, title, static_cast<int>(expected));
        ++randomCases;
    }
    std::cout << "475254 exhaustive titles, 11 literals and 5000 seeded valid random titles passed; caller input unchanged\n";
}
