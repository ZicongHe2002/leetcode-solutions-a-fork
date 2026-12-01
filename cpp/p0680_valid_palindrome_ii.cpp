#include <string>

class Solution {
    static bool isPalindrome(const std::string& text, int left, int right) {
        while (left < right) {
            if (text[left] != text[right]) return false;
            ++left;
            --right;
        }
        return true;
    }

public:
    bool validPalindrome(std::string s) {
        int left = 0;
        int right = static_cast<int>(s.size()) - 1;
        while (left < right) {
            if (s[left] != s[right]) {
                return isPalindrome(s, left + 1, right) || isPalindrome(s, left, right - 1);
            }
            ++left;
            --right;
        }
        return true;
    }
};
