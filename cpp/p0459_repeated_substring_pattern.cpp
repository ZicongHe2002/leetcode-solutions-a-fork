#include <string>
#include <vector>

class Solution {
public:
    bool repeatedSubstringPattern(std::string s) {
        const int length = static_cast<int>(s.size());
        std::vector<int> prefix(length, 0);
        for (int index = 1; index < length; ++index) {
            int matched = prefix[index - 1];
            while (matched > 0 && s[index] != s[matched]) matched = prefix[matched - 1];
            if (s[index] == s[matched]) ++matched;
            prefix[index] = matched;
        }
        const int border = prefix.back();
        const int period = length - border;
        return border > 0 && length % period == 0;
    }
};
