#include <cassert>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "../../cpp/p0228_summary_ranges.cpp"

std::vector<std::string> partitionOracle(const std::vector<int>& values) {
    if (values.empty()) return {};
    const int n = static_cast<int>(values.size());
    assert(n <= 9);
    std::vector<std::string> best;
    for (unsigned mask = 0; mask < (1u << (n - 1)); ++mask) {
        bool valid = true;
        int start = 0;
        std::vector<std::string> candidate;
        for (int end = 0; end < n; ++end) {
            const bool cut = end == n - 1 || (mask & (1u << end));
            if (!cut) continue;
            for (int index = start + 1; index <= end; ++index)
                if (static_cast<long long>(values[index]) - values[index - 1] != 1) valid = false;
            std::string text = std::to_string(values[start]);
            if (start != end) text += "->" + std::to_string(values[end]);
            candidate.push_back(text);
            start = end + 1;
        }
        if (valid && (best.empty() || candidate.size() < best.size())) best = candidate;
    }
    return best;
}

void check(const std::vector<int>& values, const std::vector<std::string>& expected, bool useOracle = true) {
    if (useOracle) assert(partitionOracle(values) == expected);
    auto input = values;
    Solution solution;
    assert(solution.summaryRanges(input) == expected);
    assert(input == values);
}

int main() {
    const int low = std::numeric_limits<int>::min(), high = std::numeric_limits<int>::max();
    check({}, {});
    check({0,1,2,4,5,7}, {"0->2","4->5","7"});
    check({0,2,3,4,6,8,9}, {"0","2->4","6","8->9"});
    check({low}, {"-2147483648"});
    check({high}, {"2147483647"});
    check({low,low+1,high-1,high}, {"-2147483648->-2147483647","2147483646->2147483647"});
    check({low,high}, {"-2147483648","2147483647"});
    check({-1,0,1}, {"-1->1"});
    for (unsigned mask = 0; mask < 512; ++mask) {
        std::vector<int> values;
        for (int bit = 0; bit < 9; ++bit) if (mask & (1u << bit)) values.push_back(bit - 4);
        check(values, partitionOracle(values));
    }
    std::vector<int> lower, upper, spaced;
    std::vector<std::string> singles;
    for (int i = 0; i < 20; ++i) {
        lower.push_back(low + i);
        upper.push_back(high - 19 + i);
        spaced.push_back(2*i);
        singles.push_back(std::to_string(2*i));
    }
    check(lower, {"-2147483648->-2147483629"}, false);
    check(upper, {"2147483628->2147483647"}, false);
    check(spaced, singles, false);
    std::cout << "8 literals, 512 subset cases against exhaustive partitions and 3 length-20 cases passed\n";
}
