#include <algorithm>
#include <numeric>
#include <string>
#include <vector>

class Solution {
public:
    std::vector<std::string> findRelativeRanks(std::vector<int>& score) {
        const int size = static_cast<int>(score.size());
        std::vector<int> order(size);
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int left, int right) {
            return score[left] > score[right];
        });
        const std::string medals[] = {"Gold Medal", "Silver Medal", "Bronze Medal"};
        std::vector<std::string> result(size);
        for (int place = 0; place < size; ++place) {
            result[order[place]] = place < 3 ? medals[place] : std::to_string(place + 1);
        }
        return result;
    }
};
