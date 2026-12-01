#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

#include "../../cpp/p0496_next_greater_element_i.cpp"

std::vector<int> scanningOracle(const std::vector<int>& queries, const std::vector<int>& values) {
    std::vector<int> result;
    for (int query : queries) {
        auto position = std::find(values.begin(), values.end(), query);
        assert(position != values.end());
        int next = -1;
        for (++position; position != values.end(); ++position) {
            if (*position > query) {
                next = *position;
                break;
            }
        }
        result.push_back(next);
    }
    return result;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> queries, std::vector<int> values,
                            const std::vector<int>& expected) {
        const auto originalQueries = queries;
        const auto originalValues = values;
        assert(solution.nextGreaterElement(queries, values) == expected);
        assert(queries == originalQueries && values == originalValues);
    };
    expect({4, 1, 2}, {1, 3, 4, 2}, {-1, 3, -1});
    expect({2, 4}, {1, 2, 3, 4}, {3, -1});
    expect({2, 1}, {2, 5, 3, 1, 4}, {5, 4});
    expect({1, 3, 2}, {3, 2, 1}, {-1, -1, -1});
    expect({0}, {0}, {-1});
    expect({0, 10000}, {0, 10000}, {10000, -1});

    int cases = 0;
    for (int length = 1; length <= 7; ++length) {
        std::vector<int> values(length);
        std::iota(values.begin(), values.end(), 0);
        do {
            std::vector<int> queries(values.rbegin(), values.rend());
            expect(queries, values, scanningOracle(queries, values));
            queries.clear();
            for (int index = 0; index < length; index += 2) queries.push_back(values[index]);
            expect(queries, values, scanningOracle(queries, values));
            cases += 2;
        } while (std::next_permutation(values.begin(), values.end()));
    }
    assert(cases == 11826);

    std::vector<int> values(1000);
    std::iota(values.begin(), values.end(), 0);
    auto queries = values;
    std::reverse(queries.begin(), queries.end());
    expect(queries, values, scanningOracle(queries, values));
    std::reverse(values.begin(), values.end());
    expect(queries, values, scanningOracle(queries, values));
    for (int index = 0; index < 1000; ++index) {
        values[index] = index % 2 == 0 ? index / 2 : 999 - index / 2;
    }
    expect(queries, values, scanningOracle(queries, values));
    std::cout << "6 literal, " << cases << " permutation-query and 3 maximum-length cases passed\n";
}
