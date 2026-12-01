#include <algorithm>
#include <vector>

class Solution {
public:
    int minimumTotal(std::vector<std::vector<int>>& triangle) {
        auto best = triangle.back();
        for (int row = static_cast<int>(triangle.size()) - 2; row >= 0; --row) {
            for (int column = 0; column <= row; ++column)
                best[column] = triangle[row][column] + std::min(best[column], best[column + 1]);
        }
        return best[0];
    }
};
