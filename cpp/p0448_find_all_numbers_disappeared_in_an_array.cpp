#include <cstdlib>
#include <vector>

class Solution {
public:
    std::vector<int> findDisappearedNumbers(std::vector<int>& nums) {
        for (int value : nums) {
            const int index = std::abs(value) - 1;
            nums[index] = -std::abs(nums[index]);
        }
        std::vector<int> missing;
        for (int index = 0; index < static_cast<int>(nums.size()); ++index) {
            if (nums[index] > 0) missing.push_back(index + 1);
        }
        return missing;
    }
};
