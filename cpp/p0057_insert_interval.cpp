#include <algorithm>
#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> insert(std::vector<std::vector<int>>& intervals,
                                         std::vector<int>& newInterval) {
        int start = newInterval[0], end = newInterval[1];
        std::size_t i = 0;
        std::vector<std::vector<int>> result;
        while (i < intervals.size() && intervals[i][1] < start) {
            result.push_back(intervals[i++]);
        }
        while (i < intervals.size() && intervals[i][0] <= end) {
            start = std::min(start, intervals[i][0]);
            end = std::max(end, intervals[i][1]);
            ++i;
        }
        result.push_back({start, end});
        while (i < intervals.size()) result.push_back(intervals[i++]);
        return result;
    }
};
