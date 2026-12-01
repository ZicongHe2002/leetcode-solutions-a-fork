#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

#include "../../cpp/p0476_number_complement.cpp"

int digitOracle(int value) {
    std::vector<int> digits;
    while (value > 0) {
        digits.push_back(value % 2);
        value /= 2;
    }
    int result = 0;
    for (auto position = digits.rbegin(); position != digits.rend(); ++position) {
        result = result * 2 + (1 - *position);
    }
    return result;
}

int main() {
    Solution solution;
    const auto expect = [&](int value, int expected) {
        assert(solution.findComplement(value) == expected);
    };
    expect(5, 2);
    expect(1, 0);
    expect(10, 5);
    expect(7, 0);
    expect(INT_MAX, 0);
    expect(1073741824, 1073741823);
    for (int value = 1; value <= 65535; ++value) expect(value, digitOracle(value));

    int boundaries = 0;
    for (int width = 1; width <= 31; ++width) {
        const unsigned int power = 1U << (width - 1);
        const unsigned int allOnes = static_cast<unsigned int>((1ULL << width) - 1ULL);
        expect(static_cast<int>(power), static_cast<int>(power - 1U));
        expect(static_cast<int>(allOnes), 0);
        boundaries += 2;
        if (width > 1) {
            expect(static_cast<int>(allOnes - 1U), 1);
            ++boundaries;
        }
    }
    std::cout << "6 literal, 65535 independent-digit and " << boundaries
              << " bit-width cases passed\n";
}
