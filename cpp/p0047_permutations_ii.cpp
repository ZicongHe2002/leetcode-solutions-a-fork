#include <algorithm>
#include <vector>

class Solution {
    static void search(const std::vector<int>& values, std::vector<bool>& used,
                       std::vector<int>& path, std::vector<std::vector<int>>& result) {
        if (path.size() == values.size()) {
            result.push_back(path);
            return;
        }
        for (std::size_t i = 0; i < values.size(); ++i) {
            if (used[i]) continue;
            if (i > 0 && values[i] == values[i - 1] && !used[i - 1]) continue;
            used[i] = true;
            path.push_back(values[i]);
            search(values, used, path, result);
            path.pop_back();
            used[i] = false;
        }
    }

public:
    std::vector<std::vector<int>> permuteUnique(std::vector<int>& nums) {
        auto values = nums;
        std::sort(values.begin(), values.end());
        std::vector<bool> used(values.size(), false);
        std::vector<int> path;
        std::vector<std::vector<int>> result;
        search(values, used, path, result);
        return result;
    }
};
