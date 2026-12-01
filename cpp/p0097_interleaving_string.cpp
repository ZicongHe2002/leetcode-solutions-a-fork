#include <string>
#include <vector>

class Solution {
public:
    bool isInterleave(std::string s1, std::string s2, std::string s3) {
        const auto m = s1.size(), n = s2.size();
        if (m + n != s3.size()) return false;
        std::vector<unsigned char> dp(n + 1, false);
        dp[0] = true;
        for (std::size_t j = 1; j <= n; ++j)
            dp[j] = dp[j - 1] && s2[j - 1] == s3[j - 1];
        for (std::size_t i = 1; i <= m; ++i) {
            dp[0] = dp[0] && s1[i - 1] == s3[i - 1];
            for (std::size_t j = 1; j <= n; ++j) {
                const char wanted = s3[i + j - 1];
                dp[j] = (dp[j] && s1[i - 1] == wanted)
                     || (dp[j - 1] && s2[j - 1] == wanted);
            }
        }
        return dp[n];
    }
};
