#include <string>
#include <vector>

class Solution {
public:
    std::vector<std::string> fizzBuzz(int n) {
        std::vector<std::string> result;
        result.reserve(n);
        for (int value = 1; value <= n; ++value) {
            std::string label;
            if (value % 3 == 0) label += "Fizz";
            if (value % 5 == 0) label += "Buzz";
            if (label.empty()) label = std::to_string(value);
            result.push_back(label);
        }
        return result;
    }
};
