#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

#include "../../cpp/p0575_distribute_candies.cpp"

int subsetOracle(const std::vector<int>& candies) {
    const int n = static_cast<int>(candies.size());
    int best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        std::vector<int> chosen;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) chosen.push_back(candies[i]);
        }
        if (static_cast<int>(chosen.size()) != n / 2) continue;
        std::sort(chosen.begin(), chosen.end());
        const int distinct = static_cast<int>(std::unique(chosen.begin(), chosen.end()) - chosen.begin());
        best = std::max(best, distinct);
    }
    return best;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> candies, int expected) {
        const auto original = candies;
        assert(solution.distributeCandies(candies) == expected);
        assert(candies == original);
    };
    expect({1, 1, 2, 2, 3, 3}, 3);
    expect({1, 1, 2, 3}, 2);
    expect({6, 6, 6, 6}, 1);
    expect({-100000, 100000}, 1);
    expect({0, 0}, 1);
    expect({-3, -2, -1, 0, 1, 2}, 3);
    expect({4, 4, 4, 4, 4, -1}, 2);
    int cases = 0;
    for (int n : {2, 4, 6, 8}) {
        int combinations = 1;
        for (int i = 0; i < n; ++i) combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int remaining = code;
            std::vector<int> candies(n);
            for (int& candy : candies) {
                candy = (remaining % 3 - 1) * 100000;
                remaining /= 3;
            }
            expect(candies, subsetOracle(candies));
            ++cases;
        }
    }
    assert(cases == 7380);
    std::vector<int> large(10000, -100000);
    expect(large, 1);
    std::iota(large.begin(), large.end(), -5000);
    expect(large, 5000);
    for (int i = 0; i < 10000; ++i) large[i] = i / 2;
    expect(large, 5000);
    std::fill(large.begin(), large.end(), 100000);
    large.back() = -100000;
    expect(large, 2);
    std::cout << "7 literal, " << cases << " subset-oracle and 4 maximum-length cases passed\n";
}
