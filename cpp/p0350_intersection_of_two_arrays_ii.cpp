#include <array>
#include <vector>

class Solution {
public:
    std::vector<int> intersect(std::vector<int>& nums1, std::vector<int>& nums2) {
        std::array<int,1001> remaining{};
        for (int value : nums1) ++remaining[value];
        std::vector<int> result;
        for (int value : nums2) {
            if (remaining[value] > 0) {
                result.push_back(value);
                --remaining[value];
            }
        }
        return result;
    }
};
