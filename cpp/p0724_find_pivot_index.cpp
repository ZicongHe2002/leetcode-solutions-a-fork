#include <vector>

class Solution {
public:
    int pivotIndex(std::vector<int>& nums) {
        long long total = 0;
        for (int value : nums) total += value;
        long long left = 0;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (left == total - left - nums[i]) return i;
            left += nums[i];
        }
        return -1;
    }
};
