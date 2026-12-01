#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "../../cpp/p0172_factorial_trailing_zeroes.cpp"

int factorCount(int number, int prime) {
    int count = 0;
    while (number % prime == 0) { number /= prime; ++count; }
    return count;
}

int main() {
    Solution solution;
    const std::vector<std::pair<int, int>> literals{
        {0,0}, {3,0}, {5,1}, {10,2}, {24,4}, {25,6}, {26,6},
        {124,28}, {125,31}, {625,156}, {3125,781}, {10000,2499}
    };
    for (const auto& item : literals) assert(solution.trailingZeroes(item.first) == item.second);
    int twos = 0, fives = 0;
    for (int n = 0; n <= 10000; ++n) {
        if (n > 0) {
            twos += factorCount(n, 2);
            fives += factorCount(n, 5);
        }
        assert(solution.trailingZeroes(n) == std::min(twos, fives));
    }
    std::uint64_t factorial = 1;
    for (int n = 0; n <= 20; ++n) {
        if (n > 0) factorial *= n;
        auto remaining = factorial;
        int zeroes = 0;
        while (remaining % 10 == 0) { remaining /= 10; ++zeroes; }
        assert(solution.trailingZeroes(n) == zeroes);
    }
    std::cout << "All 10001 official inputs, 21 explicit factorials and 12 literal boundaries passed\n";
}
