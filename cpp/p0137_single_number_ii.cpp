#include <cstdint>
#include <vector>

class Solution {
public:
    int singleNumber(std::vector<int>& nums) {
        std::uint32_t ones = 0, twos = 0;
        for (int value : nums) {
            const auto bits = static_cast<std::uint32_t>(value);
            ones = (ones ^ bits) & ~twos;
            twos = (twos ^ bits) & ~ones;
        }
        std::int64_t result = ones;
        if (ones & (std::uint32_t{1} << 31)) result -= std::int64_t{1} << 32;
        return static_cast<int>(result);
    }
};
