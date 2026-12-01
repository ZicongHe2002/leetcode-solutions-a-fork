#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0122_best_time_to_buy_and_sell_stock_ii.cpp"

int intervalOracle(const std::vector<int>& prices, int start = 0) {
    int best = 0;
    for (int buy = start; buy < static_cast<int>(prices.size()); ++buy)
        for (int sell = buy + 1; sell < static_cast<int>(prices.size()); ++sell)
            best = std::max(best, prices[sell] - prices[buy] + intervalOracle(prices, sell + 1));
    return best;
}

void check(Solution& solution, std::vector<int> prices, int expected) {
    const auto original = prices;
    assert(solution.maxProfit(prices) == expected);
    assert(prices == original);
}

int main() {
    Solution solution;
    check(solution, {7, 1, 5, 3, 6, 4}, 7);
    check(solution, {1, 2, 3, 4, 5}, 4);
    check(solution, {7, 6, 4, 3, 1}, 0);
    check(solution, {0}, 0);
    check(solution, {2, 2, 2}, 0);
    check(solution, {0, 10000, 0, 10000}, 20000);
    check(solution, {1, 3, 3, 2, 5}, 5);
    check(solution, {2, 1, 2, 0, 1}, 2);
    const int alphabet[] = {0, 1, 2, 5};
    int cases = 0, combinations = 4;
    for (int length = 1; length <= 8; ++length, combinations *= 4) {
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::vector<int> prices(length);
            for (int& value : prices) { value = alphabet[encoded % 4]; encoded /= 4; }
            check(solution, prices, intervalOracle(prices));
            ++cases;
        }
    }
    assert(cases == 87380);
    check(solution, std::vector<int>(30000, 10000), 0);
    std::vector<int> alternating, rising, falling;
    for (int i = 0; i < 30000; ++i) {
        alternating.push_back(i % 2 ? 10000 : 0);
        rising.push_back(i / 3);
        falling.push_back(10000 - i / 3);
    }
    check(solution, alternating, 150000000);
    check(solution, rising, 9999);
    check(solution, falling, 0);
    std::cout << "87380 exhaustive price arrays, 8 literals and 4 length-30000 cases passed; input unchanged\n";
}
