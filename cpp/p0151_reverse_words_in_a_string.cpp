#include <algorithm>
#include <string>

class Solution {
public:
    std::string reverseWords(std::string s) {
        std::size_t read = 0, write = 0;
        while (read < s.size()) {
            while (read < s.size() && s[read] == ' ') ++read;
            if (read == s.size()) break;
            if (write != 0) s[write++] = ' ';
            while (read < s.size() && s[read] != ' ') s[write++] = s[read++];
        }
        s.resize(write);
        std::reverse(s.begin(), s.end());
        for (std::size_t begin = 0; begin < s.size();) {
            std::size_t end = begin;
            while (end < s.size() && s[end] != ' ') ++end;
            std::reverse(s.begin() + begin, s.begin() + end);
            begin = end + 1;
        }
        return s;
    }
};
