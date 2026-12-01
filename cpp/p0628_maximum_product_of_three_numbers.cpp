#include <algorithm>
#include <limits>
#include <vector>

class Solution {
public:
    int maximumProduct(std::vector<int>& nums) {
        int largest = std::numeric_limits<int>::lowest();
        int second = largest;
        int third = largest;
        int smallest = std::numeric_limits<int>::max();
        int nextSmallest = smallest;
        for (int value : nums) {
            if (value > largest) {
                third = second;
                second = largest;
                largest = value;
            } else if (value > second) {
                third = second;
                second = value;
            } else if (value > third) {
                third = value;
            }
            if (value < smallest) {
                nextSmallest = smallest;
                smallest = value;
            } else if (value < nextSmallest) {
                nextSmallest = value;
            }
        }
        return std::max(largest * second * third, smallest * nextSmallest * largest);
    }
};
