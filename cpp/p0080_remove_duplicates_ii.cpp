#include <vector>

class Solution {
public:
    int removeDuplicates(std::vector<int>& nums) {
        std::size_t write = 0;
        for (std::size_t read = 0; read < nums.size(); ++read) {
            const int value = nums[read];
            if (write < 2 || value != nums[write - 2]) {
                nums[write] = value;
                ++write;
            }
        }
        return static_cast<int>(write);
    }
};
