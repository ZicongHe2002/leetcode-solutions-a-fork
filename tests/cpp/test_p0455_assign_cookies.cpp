#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <vector>

#include "../../cpp/p0455_assign_cookies.cpp"

int assignmentOracle(const std::vector<int>& children, const std::vector<int>& cookies,
                     int child = 0, unsigned int used = 0) {
    if (child == static_cast<int>(children.size())) return 0;
    int best = assignmentOracle(children, cookies, child + 1, used);
    for (int cookie = 0; cookie < static_cast<int>(cookies.size()); ++cookie) {
        const unsigned int bit = 1U << cookie;
        if (!(used & bit) && cookies[cookie] >= children[child]) {
            best = std::max(best, 1 + assignmentOracle(children, cookies, child + 1, used | bit));
        }
    }
    return best;
}

std::vector<std::vector<int>> arrays(bool allowEmpty) {
    std::vector<std::vector<int>> result;
    if (allowEmpty) result.push_back({});
    int combinations = 1;
    for (int length = 1; length <= 4; ++length) {
        combinations *= 3;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            int remaining = encoding;
            std::vector<int> values(length);
            for (int& value : values) {
                value = remaining % 3 + 1;
                remaining /= 3;
            }
            result.push_back(values);
        }
    }
    return result;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> children, std::vector<int> cookies, int expected) {
        assert(solution.findContentChildren(children, cookies) == expected);
    };
    expect({1, 2, 3}, {1, 1}, 1);
    expect({1, 2}, {1, 2, 3}, 2);
    expect({1}, {}, 0);
    expect({2}, {1}, 0);
    expect({1}, {2}, 1);
    expect({2, 2}, {2, 2}, 2);
    expect({1, 3}, {3}, 1);
    expect({INT_MAX}, {INT_MAX}, 1);

    int pairs = 0;
    const auto childArrays = arrays(false);
    const auto cookieArrays = arrays(true);
    for (const auto& children : childArrays) {
        for (const auto& cookies : cookieArrays) {
            expect(children, cookies, assignmentOracle(children, cookies));
            ++pairs;
        }
    }
    assert(pairs == 14520);

    expect(std::vector<int>(30000, 1), std::vector<int>(30000, 1), 30000);
    expect(std::vector<int>(30000, INT_MAX), std::vector<int>(30000, 1), 0);
    std::vector<int> children(30000);
    std::iota(children.begin(), children.end(), 1);
    auto cookies = children;
    std::reverse(cookies.begin(), cookies.end());
    expect(children, cookies, 30000);
    expect(std::vector<int>(30000, 2), std::vector<int>(29999, 2), 29999);
    std::cout << "8 literal, " << pairs
              << " exhaustive-assignment and 4 large cases passed\n";
}
