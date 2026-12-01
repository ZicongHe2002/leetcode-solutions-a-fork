#include <unordered_map>
#include <vector>

class Solution {
public:
    bool containsNearbyDuplicate(std::vector<int>& nums, int k) {
        std::unordered_map<int, int> latest;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            const auto found = latest.find(nums[i]);
            if (found != latest.end() && i - found->second <= k) return true;
            latest[nums[i]] = i;
        }
        return false;
    }
};
