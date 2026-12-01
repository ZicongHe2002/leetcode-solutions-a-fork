#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0485_max_consecutive_ones.cpp"

int allSubarraysOracle(const std::vector<int>& values) {
    int best = 0;
    for (int left = 0; left < static_cast<int>(values.size()); ++left) {
        int sum = 0;
        for (int right = left; right < static_cast<int>(values.size()); ++right) {
            sum += values[right];
            const int length = right - left + 1;
            if (sum == length) best = std::max(best, length);
        }
    }
    return best;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> values, int expected) {
        const auto original = values;
        assert(solution.findMaxConsecutiveOnes(values) == expected);
        assert(values == original);
    };
    expect({1, 1, 0, 1, 1, 1}, 3);
    expect({1, 0, 1, 1, 0, 1}, 2);
    expect({0}, 0);
    expect({1}, 1);
    expect({1, 1, 1, 0, 1}, 3);
    expect({0, 0, 1, 1, 0, 0}, 2);
    expect({1, 0, 1, 0, 1}, 1);

    int cases = 0;
    for (int length = 1; length <= 15; ++length) {
        for (int mask = 0; mask < (1 << length); ++mask) {
            std::vector<int> values(length);
            for (int index = 0; index < length; ++index) values[index] = (mask >> index) & 1;
            expect(values, allSubarraysOracle(values));
            ++cases;
        }
    }
    assert(cases == 65534);
    expect(std::vector<int>(100000, 0), 0);
    expect(std::vector<int>(100000, 1), 100000);
    std::vector<int> separated(100000, 1);
    separated[99998] = 0;
    expect(separated, 99998);
    std::cout << "7 literal, " << cases
              << " subarray-oracle and 3 maximum-length cases passed\n";
}
