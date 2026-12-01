#include <utility>
#include <vector>

class Solution {
public:
    void sortColors(std::vector<int>& nums) {
        std::size_t low = 0, current = 0, high = nums.size();
        while (current < high) {
            if (nums[current] == 0) {
                std::swap(nums[low], nums[current]);
                ++low;
                ++current;
            } else if (nums[current] == 1) {
                ++current;
            } else {
                --high;
                std::swap(nums[current], nums[high]);
            }
        }
    }
};
