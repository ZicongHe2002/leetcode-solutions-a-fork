#include <array>
#include <string>

class Solution {
public:
    int longestPalindrome(std::string s) {
        std::array<int,52> counts{};
        for (char c : s) {
            const int index = c >= 'a' && c <= 'z' ? c-'a' : c-'A'+26;
            ++counts[index];
        }
        int length = 0;
        bool hasOdd = false;
        for (int count : counts) {
            length += (count/2)*2;
            if (count%2 != 0) hasOdd = true;
        }
        return length + (hasOdd ? 1 : 0);
    }
};
