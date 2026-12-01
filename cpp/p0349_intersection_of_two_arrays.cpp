#include <array>
#include <vector>

class Solution {
public:
    std::vector<int> intersection(std::vector<int>& nums1, std::vector<int>& nums2) {
        std::array<bool,1001> available{};
        for (int value : nums1) available[value] = true;
        std::vector<int> result;
        for (int value : nums2) {
            if (available[value]) {
                result.push_back(value);
                available[value] = false;
            }
        }
        return result;
    }
};
