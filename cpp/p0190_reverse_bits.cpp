#include <cstdint>

class Solution {
public:
    int reverseBits(int n) {
        std::uint32_t remaining = static_cast<std::uint32_t>(n);
        std::uint32_t result = 0;
        for (int bit = 0; bit < 32; ++bit) {
            result = (result << 1) | (remaining & 1u);
            remaining >>= 1;
        }
        return static_cast<int>(result);
    }
};
