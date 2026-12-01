#include <bitset>
#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0693_binary_number_with_alternating_bits.cpp"

bool stringOracle(int value) {
    const auto text = std::bitset<31>(value).to_string();
    const auto first = text.find('1');
    for (std::size_t i = first + 1; i < text.size(); ++i) {
        if (text[i] == text[i - 1]) return false;
    }
    return true;
}

int main() {
    Solution solution;
    const auto expect = [&](int value, bool expected) {
        assert(solution.hasAlternatingBits(value) == expected);
    };
    expect(1, true);
    expect(2, true);
    expect(3, false);
    expect(5, true);
    expect(7, false);
    expect(10, true);
    expect(11, false);
    expect(1431655765, true);
    expect(715827882, true);
    expect(2147483647, false);
    for (int value = 1; value <= 65535; ++value) expect(value, stringOracle(value));
    for (int bit = 0; bit <= 30; ++bit) {
        expect(static_cast<int>(1U << bit), bit < 2);
    }
    unsigned int alternating = 0;
    for (int length = 1; length <= 31; ++length) {
        alternating = (alternating << 1) | static_cast<unsigned int>(length % 2);
        expect(static_cast<int>(alternating), true);
    }
    std::cout << "10 literal, 65535 string-oracle, 31 powers and 31 alternating-pattern cases passed\n";
}
