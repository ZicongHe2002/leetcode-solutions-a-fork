#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    int findContentChildren(std::vector<int>& g, std::vector<int>& s) {
        std::sort(g.begin(), g.end());
        std::sort(s.begin(), s.end());
        std::size_t child = 0;
        for (int cookie : s) {
            if (child == g.size()) break;
            if (cookie >= g[child]) ++child;
        }
        return static_cast<int>(child);
    }
};
