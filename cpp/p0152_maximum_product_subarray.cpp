#include <algorithm>
#include <vector>

class Solution {
public:
    int maxProduct(std::vector<int>& nums) {
        int largest = nums.front(), smallest = nums.front(), answer = nums.front();
        for (std::size_t i = 1; i < nums.size(); ++i) {
            const int value = nums[i];
            const int extendLargest = largest * value;
            const int extendSmallest = smallest * value;
            largest = std::max({value, extendLargest, extendSmallest});
            smallest = std::min({value, extendLargest, extendSmallest});
            answer = std::max(answer, largest);
        }
        return answer;
    }
};
