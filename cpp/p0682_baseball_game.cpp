#include <string>
#include <vector>

class Solution {
public:
    int calPoints(std::vector<std::string>& operations) {
        std::vector<int> scores;
        for (const auto& operation : operations) {
            if (operation == "C") {
                scores.pop_back();
            } else if (operation == "D") {
                scores.push_back(2 * scores.back());
            } else if (operation == "+") {
                const auto size = scores.size();
                scores.push_back(scores[size - 1] + scores[size - 2]);
            } else {
                scores.push_back(std::stoi(operation));
            }
        }
        long long total = 0;
        for (int score : scores) total += score;
        return static_cast<int>(total);
    }
};
