#include <string>

class Solution {
public:
    int lengthOfLastWord(std::string s) {
        std::size_t end = s.size();
        while (end > 0 && s[end - 1] == ' ') --end;
        std::size_t begin = end;
        while (begin > 0 && s[begin - 1] != ' ') --begin;
        return static_cast<int>(end - begin);
    }
};
