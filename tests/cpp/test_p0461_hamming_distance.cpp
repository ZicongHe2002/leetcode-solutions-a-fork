#include <cassert>
#include <climits>
#include <iostream>

#include "../../cpp/p0461_hamming_distance.cpp"

int positionalOracle(unsigned int left, unsigned int right) {
    int differences = 0;
    for (int bit = 0; bit < 31; ++bit) {
        if (((left >> bit) & 1U) != ((right >> bit) & 1U)) ++differences;
    }
    return differences;
}

int main() {
    Solution solution;
    const auto expect = [&](int left, int right, int expected) {
        assert(solution.hammingDistance(left, right) == expected);
    };
    expect(1, 4, 2);
    expect(3, 1, 1);
    expect(0, 0, 0);
    expect(INT_MAX, 0, 31);
    expect(INT_MAX, INT_MAX, 0);
    expect(1431655765, 715827882, 31);

    int pairs = 0;
    for (int left = 0; left < 256; ++left) {
        for (int right = 0; right < 256; ++right) {
            expect(left, right, positionalOracle(left, right));
            ++pairs;
        }
    }
    int boundaries = 0;
    for (int bit = 0; bit < 31; ++bit) {
        const int single = static_cast<int>(1U << bit);
        expect(single, 0, 1);
        expect(INT_MAX, single, 30);
        boundaries += 2;
    }
    for (int width = 1; width <= 31; ++width) {
        const int prefix = static_cast<int>((1U << width) - 1U);
        expect(0, prefix, width);
        ++boundaries;
    }
    std::cout << "6 literal, " << pairs << " positional-oracle and " << boundaries
              << " bit-boundary cases passed\n";
}
