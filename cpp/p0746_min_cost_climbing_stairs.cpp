#include <algorithm>
#include <vector>

class Solution {
public:
    int minCostClimbingStairs(std::vector<int>& cost) {
        int twoBack = 0, oneBack = 0;
        for (int step = 2; step <= static_cast<int>(cost.size()); ++step) {
            const int current = std::min(oneBack + cost[step - 1],
                                         twoBack + cost[step - 2]);
            twoBack = oneBack;
            oneBack = current;
        }
        return oneBack;
    }
};
