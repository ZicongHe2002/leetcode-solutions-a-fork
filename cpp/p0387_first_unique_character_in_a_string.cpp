#include <array>
#include <string>

class Solution {
public:
    int firstUniqChar(std::string s) {
        std::array<int, 26> count{};
        for (char character : s) ++count[character - 'a'];
        for (int index = 0; index < static_cast<int>(s.size()); ++index) {
            if (count[s[index] - 'a'] == 1) return index;
        }
        return -1;
    }
};
