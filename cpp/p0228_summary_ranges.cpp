#include <string>
#include <vector>

class Solution {
public:
    std::vector<std::string> summaryRanges(std::vector<int>& nums) {
        std::vector<std::string> result;
        std::size_t i = 0;
        while (i < nums.size()) {
            const std::size_t start = i;
            while (i + 1 < nums.size() &&
                   static_cast<long long>(nums[i + 1]) == static_cast<long long>(nums[i]) + 1) {
                ++i;
            }
            std::string range = std::to_string(nums[start]);
            if (start != i) range += "->" + std::to_string(nums[i]);
            result.push_back(range);
            ++i;
        }
        return result;
    }
};
