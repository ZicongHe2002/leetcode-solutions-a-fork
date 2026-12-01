#include <string>
#include <utility>

class Solution {
    static bool isVowel(char c) {
        switch (c) {
            case 'a': case 'e': case 'i': case 'o': case 'u':
            case 'A': case 'E': case 'I': case 'O': case 'U':
                return true;
            default:
                return false;
        }
    }

public:
    std::string reverseVowels(std::string s) {
        int left = 0;
        int right = static_cast<int>(s.size()) - 1;
        while (left < right) {
            while (left < right && !isVowel(s[left])) ++left;
            while (left < right && !isVowel(s[right])) --right;
            if (left < right) {
                std::swap(s[left],s[right]);
                ++left;
                --right;
            }
        }
        return s;
    }
};
