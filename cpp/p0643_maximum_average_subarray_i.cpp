#include <algorithm>
#include <vector>

class Solution {
public:
    double findMaxAverage(std::vector<int>& nums, int k) {
        int sum = 0;
        for (int i = 0; i < k; ++i) sum += nums[i];
        int best = sum;
        for (int right = k; right < static_cast<int>(nums.size()); ++right) {
            sum += nums[right] - nums[right - k];
            best = std::max(best, sum);
        }
        return static_cast<double>(best) / k;
    }
};
