#include <algorithm>
#include <vector>

class Solution {
public:
    int findMaxConsecutiveOnes(std::vector<int>& nums) {
        int current = 0;
        int best = 0;
        for (int value : nums) {
            current = value == 1 ? current + 1 : 0;
            best = std::max(best, current);
        }
        return best;
    }
};
