#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> matrixReshape(std::vector<std::vector<int>>& mat, int r, int c) {
        const int rows = static_cast<int>(mat.size());
        const int columns = static_cast<int>(mat.front().size());
        const int count = rows * columns;
        if (r * c != count) return mat;
        std::vector<std::vector<int>> result(r);
        for (auto& row : result) row.resize(c);
        for (int index = 0; index < count; ++index) {
            result[index / c][index % c] = mat[index / columns][index % columns];
        }
        return result;
    }
};
