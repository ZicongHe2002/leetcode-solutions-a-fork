#include <algorithm>
#include <string>

class Solution {
public:
    std::string addStrings(std::string num1, std::string num2) {
        int left = static_cast<int>(num1.size()) - 1;
        int right = static_cast<int>(num2.size()) - 1;
        int carry = 0;
        std::string result;
        result.reserve(std::max(num1.size(), num2.size()) + 1);
        while (left >= 0 || right >= 0 || carry != 0) {
            int sum = carry;
            if (left >= 0) sum += num1[left--] - '0';
            if (right >= 0) sum += num2[right--] - '0';
            result.push_back(static_cast<char>('0' + sum % 10));
            carry = sum / 10;
        }
        std::reverse(result.begin(), result.end());
        return result;
    }
};
