#include <cassert>
#include <iostream>
#include <limits>
#include <vector>

#include "../../cpp/p0492_construct_the_rectangle.cpp"

std::vector<int> allWidthsOracle(int area) {
    int bestGap = std::numeric_limits<int>::max();
    std::vector<int> result;
    for (int width = 1; width <= area; ++width) {
        if (area % width != 0) continue;
        const int length = area / width;
        if (length >= width && length - width < bestGap) {
            bestGap = length - width;
            result = {length, width};
        }
    }
    return result;
}

int main() {
    Solution solution;
    const auto expect = [&](int area, const std::vector<int>& expected) {
        const auto result = solution.constructRectangle(area);
        assert(result == expected);
        assert(result.size() == 2 && result[0] >= result[1] && result[1] > 0);
        assert(1LL * result[0] * result[1] == area);
    };
    expect(4, {2, 2});
    expect(37, {37, 1});
    expect(122122, {427, 286});
    expect(1, {1, 1});
    expect(2, {2, 1});
    expect(20, {5, 4});
    expect(49, {7, 7});
    for (int area = 1; area <= 4096; ++area) expect(area, allWidthsOracle(area));
    expect(9998244, {3162, 3162});
    expect(10000000, {3200, 3125});
    expect(9999991, allWidthsOracle(9999991));
    assert(allWidthsOracle(9998244) == (std::vector<int>{3162, 3162}));
    assert(allWidthsOracle(10000000) == (std::vector<int>{3200, 3125}));
    std::cout << "7 literal, 4096 exhaustive-area and 3 upper-bound cases passed\n";
}
