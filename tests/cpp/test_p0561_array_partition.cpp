#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

#include "../../cpp/p0561_array_partition.cpp"

int pairingOracle(const std::vector<int>& values) {
    if (values.empty()) return 0;
    int best = std::numeric_limits<int>::min();
    for (std::size_t partner = 1; partner < values.size(); ++partner) {
        std::vector<int> remaining;
        for (std::size_t index = 1; index < values.size(); ++index) {
            if (index != partner) remaining.push_back(values[index]);
        }
        best = std::max(best, std::min(values[0], values[partner]) + pairingOracle(remaining));
    }
    return best;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> values, int expected) {
        assert(solution.arrayPairSum(values) == expected);
    };
    expect({1, 4, 3, 2}, 4);
    expect({6, 2, 6, 5, 1, 2}, 9);
    expect({-4, -3, -2, -1}, -6);
    expect({1, 1}, 1);
    expect({-10000, 10000}, -10000);
    expect({0, 0, 0, 0}, 0);
    expect({3, -1, 2, -2}, 0);
    const int alphabet[] = {-2, 0, 3};
    int cases = 0;
    int combinations = 1;
    for (int length = 2; length <= 8; length += 2) {
        combinations *= 9;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            std::vector<int> values(length);
            int remaining = encoding;
            for (int& value : values) {
                value = alphabet[remaining % 3];
                remaining /= 3;
            }
            expect(values, pairingOracle(values));
            ++cases;
        }
    }
    assert(cases == 7380);
    expect(std::vector<int>(20000, -10000), -100000000);
    expect(std::vector<int>(20000, 10000), 100000000);
    std::vector<int> large(20000);
    std::iota(large.begin(), large.end(), -10000);
    expect(large, -10000);
    for (int index = 0; index < 20000; ++index) large[index] = index % 2 == 0 ? -10000 : 10000;
    expect(large, 0);
    std::cout << "7 literal, " << cases << " exhaustive-pairing and 4 maximum-length cases passed\n";
}
