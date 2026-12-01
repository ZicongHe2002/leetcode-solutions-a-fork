#include <algorithm>
#include <vector>

class Solution {
public:
    int maxCount(int m, int n, std::vector<std::vector<int>>& ops) {
        for (const auto& operation : ops) {
            m = std::min(m, operation[0]);
            n = std::min(n, operation[1]);
        }
        return m * n;
    }
};
