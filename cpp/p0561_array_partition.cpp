#include <algorithm>
#include <vector>

class Solution {
public:
    int arrayPairSum(std::vector<int>& nums) {
        std::sort(nums.begin(), nums.end());
        int sum = 0;
        for (std::size_t index = 0; index < nums.size(); index += 2) sum += nums[index];
        return sum;
    }
};
