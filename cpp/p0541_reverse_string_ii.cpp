#include <algorithm>
#include <string>

class Solution {
public:
    std::string reverseStr(std::string s, int k) {
        const int size = static_cast<int>(s.size());
        for (int start = 0; start < size; start += 2 * k) {
            const int end = std::min(start + k, size);
            std::reverse(s.begin() + start, s.begin() + end);
        }
        return s;
    }
};
