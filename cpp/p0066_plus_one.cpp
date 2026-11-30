#include <vector>

class Solution {
public:
    std::vector<int> plusOne(std::vector<int>& digits) {
        auto result = digits;
        for (std::size_t i = result.size(); i > 0; --i) {
            if (result[i - 1] < 9) {
                ++result[i - 1];
                return result;
            }
            result[i - 1] = 0;
        }
        result.insert(result.begin(), 1);
        return result;
    }
};
