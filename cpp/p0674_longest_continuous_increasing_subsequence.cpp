#include <algorithm>
#include <vector>

class Solution {
public:
    int findLengthOfLCIS(std::vector<int>& nums) {
        int current = 1;
        int best = 1;
        for (int i = 1; i < static_cast<int>(nums.size()); ++i) {
            current = nums[i] > nums[i - 1] ? current + 1 : 1;
            best = std::max(best, current);
        }
        return best;
    }
};
