#include <algorithm>
#include <string>

class Solution {
public:
    std::string reverseWords(std::string s) {
        const int size = static_cast<int>(s.size());
        int start = 0;
        for (int end = 0; end <= size; ++end) {
            if (end == size || s[end] == ' ') {
                std::reverse(s.begin() + start, s.begin() + end);
                start = end + 1;
            }
        }
        return s;
    }
};
