#include <cassert>
#include <climits>
#include <iostream>

#include "../../cpp/p0441_arranging_coins.cpp"

int subtractionOracle(int coins) {
    int rows = 0;
    while (coins >= rows + 1) coins -= ++rows;
    return rows;
}

int main() {
    Solution solution;
    assert(solution.arrangeCoins(5) == 2);
    assert(solution.arrangeCoins(8) == 3);
    assert(solution.arrangeCoins(1) == 1);
    assert(solution.arrangeCoins(2) == 1);
    assert(solution.arrangeCoins(3) == 2);
    assert(solution.arrangeCoins(4) == 2);
    assert(solution.arrangeCoins(6) == 3);
    assert(solution.arrangeCoins(10) == 4);
    assert(solution.arrangeCoins(INT_MAX) == 65535);
    assert(solution.arrangeCoins(2147450879) == 65534);
    assert(solution.arrangeCoins(2147450880) == 65535);

    for (int coins = 1; coins <= 10000; ++coins) {
        assert(solution.arrangeCoins(coins) == subtractionOracle(coins));
    }

    int boundaries = 0;
    for (long long rows = 1; rows <= 65535; ++rows) {
        const long long threshold = rows * (rows + 1) / 2;
        if (threshold > 1) {
            assert(solution.arrangeCoins(static_cast<int>(threshold - 1)) == rows - 1);
            ++boundaries;
        }
        assert(solution.arrangeCoins(static_cast<int>(threshold)) == rows);
        assert(solution.arrangeCoins(static_cast<int>(threshold + 1)) == rows);
        boundaries += 2;
    }
    assert(boundaries == 196604);
    std::cout << "11 literal, 10000 repeated-subtraction and " << boundaries
              << " triangular-boundary cases passed\n";
}
