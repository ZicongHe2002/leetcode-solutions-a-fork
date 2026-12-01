#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <random>
#include <utility>
#include <vector>

#include "../../cpp/p0190_reverse_bits.cpp"

int textOracle(int number) {
    auto text = std::bitset<32>(static_cast<std::uint32_t>(number)).to_string();
    std::reverse(text.begin(), text.end());
    const auto result = std::bitset<32>(text).to_ullong();
    assert(result <= static_cast<unsigned long long>(std::numeric_limits<std::int32_t>::max()));
    return static_cast<int>(result);
}

void check(Solution& solution, int number, int expected) {
    assert(number >= 0 && number % 2 == 0);
    assert(textOracle(number) == expected);
    const int actual = solution.reverseBits(number);
    assert(actual == expected && actual >= 0 && actual % 2 == 0);
    assert(std::bitset<32>(actual).count() == std::bitset<32>(number).count());
    assert(solution.reverseBits(actual) == number);
}

int main() {
    Solution solution;
    const std::vector<std::pair<int, int>> literals{
        {0,0}, {2,1073741824}, {1073741824,2}, {43261596,964176192},
        {2147483644,1073741822}, {2147483646,2147483646}, {0x55555554,0x2AAAAAAA}
    };
    for (const auto& item : literals) check(solution, item.first, item.second);
    for (int bit = 1; bit <= 30; ++bit)
        check(solution, static_cast<int>(std::uint32_t{1} << bit), static_cast<int>(std::uint32_t{1} << (31 - bit)));
    for (int code = 0; code < 32768; ++code) {
        check(solution, code * 2, textOracle(code * 2));
        const int upper = static_cast<int>(static_cast<std::uint32_t>(code) << 16);
        check(solution, upper, textOracle(upper));
    }
    std::mt19937 rng(190);
    std::uniform_int_distribution<int> halfRange(0, 1073741823);
    for (int i = 0; i < 10000; ++i) {
        const int number = halfRange(rng) * 2;
        check(solution, number, textOracle(number));
    }
    std::cout << "7 literals, 30 single bits, 65536 window cases and 10000 seeded contract inputs passed; popcount and involution verified\n";
}
