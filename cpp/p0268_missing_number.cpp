#include <vector>

class Solution {
public:
    int missingNumber(std::vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        int missing = n;
        for (int i = 0; i < n; ++i) missing ^= i ^ nums[i];
        return missing;
    }
};
