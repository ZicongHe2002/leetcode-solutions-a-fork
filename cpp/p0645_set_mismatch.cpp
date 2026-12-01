#include <vector>

class Solution {
public:
    std::vector<int> findErrorNums(std::vector<int>& nums) {
        const int size = static_cast<int>(nums.size());
        std::vector<int> frequency(size + 1);
        for (int value : nums) ++frequency[value];
        int duplicate = 0;
        int missing = 0;
        for (int value = 1; value <= size; ++value) {
            if (frequency[value] == 2) duplicate = value;
            if (frequency[value] == 0) missing = value;
        }
        return {duplicate, missing};
    }
};
