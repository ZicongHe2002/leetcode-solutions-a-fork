#include <algorithm>
#include <string>

class Solution {
public:
    std::string addBinary(std::string a, std::string b) {
        std::size_t i = a.size(), j = b.size();
        int carry = 0;
        std::string result;
        result.reserve(std::max(i, j) + 1);
        while (i > 0 || j > 0 || carry != 0) {
            int sum = carry;
            if (i > 0) sum += a[--i] - '0';
            if (j > 0) sum += b[--j] - '0';
            result.push_back(static_cast<char>('0' + sum % 2));
            carry = sum / 2;
        }
        std::reverse(result.begin(), result.end());
        return result;
    }
};
