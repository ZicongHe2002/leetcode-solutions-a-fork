#include <algorithm>
#include <cstdint>
#include <string>

class Solution {
public:
    std::string toHex(int num) {
        std::uint32_t value = static_cast<std::uint32_t>(num);
        if (value == 0) return "0";
        constexpr char digits[] = "0123456789abcdef";
        std::string result;
        while (value != 0) {
            result += digits[value & 15u];
            value >>= 4;
        }
        std::reverse(result.begin(),result.end());
        return result;
    }
};
