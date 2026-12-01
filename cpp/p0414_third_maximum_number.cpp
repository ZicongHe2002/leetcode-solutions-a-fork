#include <limits>
#include <vector>

class Solution {
public:
    int thirdMax(std::vector<int>& nums) {
        const long long missing = std::numeric_limits<long long>::lowest();
        long long first = missing;
        long long second = missing;
        long long third = missing;
        for (int value : nums) {
            if (value == first || value == second || value == third) continue;
            if (value > first) {
                third = second;
                second = first;
                first = value;
            } else if (value > second) {
                third = second;
                second = value;
            } else if (value > third) {
                third = value;
            }
        }
        return static_cast<int>(third == missing ? first : third);
    }
};
