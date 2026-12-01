#include <algorithm>
#include <string>

class Solution {
public:
    int countBinarySubstrings(std::string s) {
        int previous = 0;
        int current = 1;
        int count = 0;
        for (int i = 1; i < static_cast<int>(s.size()); ++i) {
            if (s[i] == s[i - 1]) {
                ++current;
            } else {
                count += std::min(previous, current);
                previous = current;
                current = 1;
            }
        }
        return count + std::min(previous, current);
    }
};
