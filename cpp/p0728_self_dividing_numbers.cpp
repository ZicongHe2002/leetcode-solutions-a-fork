#include <vector>

class Solution {
    bool selfDividing(int value) {
        for (int remaining = value; remaining > 0; remaining /= 10) {
            const int digit = remaining % 10;
            if (digit == 0 || value % digit != 0) return false;
        }
        return true;
    }

public:
    std::vector<int> selfDividingNumbers(int left, int right) {
        std::vector<int> result;
        for (int value = left; value <= right; ++value) {
            if (selfDividing(value)) result.push_back(value);
        }
        return result;
    }
};
