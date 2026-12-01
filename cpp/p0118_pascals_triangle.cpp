#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> generate(int numRows) {
        std::vector<std::vector<int>> result;
        result.reserve(numRows);
        for (int row = 0; row < numRows; ++row) {
            result.emplace_back(row + 1, 1);
            for (int column = 1; column < row; ++column)
                result[row][column] = result[row - 1][column - 1] + result[row - 1][column];
        }
        return result;
    }
};
