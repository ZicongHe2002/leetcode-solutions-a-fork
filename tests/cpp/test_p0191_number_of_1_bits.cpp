#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <utility>
#include <vector>

#include "../../cpp/p0191_number_of_1_bits.cpp"

int textOracle(int number) {
    const auto text = std::bitset<32>(static_cast<std::uint32_t>(number)).to_string();
    return static_cast<int>(std::count(text.begin(), text.end(), '1'));
}

void check(Solution& solution, int number, int expected) {
    assert(number >= 1);
    assert(textOracle(number) == expected);
    assert(solution.hammingWeight(number) == expected);
}

int main() {
    Solution solution;
    const std::vector<std::pair<int, int>> literals{
        {1,1}, {11,3}, {128,1}, {2147483645,30}, {2147483647,31},
        {1073741825,2}, {0x55555555,16}, {0x2AAAAAAA,15}
    };
    for (const auto& item : literals) check(solution, item.first, item.second);
    for (int bit = 0; bit < 31; ++bit) {
        check(solution, static_cast<int>(std::uint32_t{1} << bit), 1);
        const auto ones = (std::uint32_t{1} << (bit + 1)) - 1;
        check(solution, static_cast<int>(ones), bit + 1);
    }
    for (int number = 1; number <= 65535; ++number)
        check(solution, number, textOracle(number));
    std::mt19937 rng(191);
    std::uniform_int_distribution<int> values(1, std::numeric_limits<std::int32_t>::max());
    for (int trial = 0; trial < 10000; ++trial) {
        const int number = values(rng);
        check(solution, number, textOracle(number));
    }
    std::cout << "8 literals, 62 sparse/dense patterns, 65535 small inputs and 10000 seeded inputs passed\n";
}
