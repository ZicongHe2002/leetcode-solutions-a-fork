#include <vector>

class Solution {
public:
    int maxProfit(std::vector<int>& prices) {
        int profit = 0;
        for (std::size_t day = 1; day < prices.size(); ++day)
            if (prices[day] > prices[day - 1]) profit += prices[day] - prices[day - 1];
        return profit;
    }
};
