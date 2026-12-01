#include <string>

class Solution {
public:
    bool isSubsequence(std::string s, std::string t) {
        std::size_t matched = 0;
        for (char c : t) {
            if (matched < s.size() && s[matched] == c) ++matched;
        }
        return matched == s.size();
    }
};
