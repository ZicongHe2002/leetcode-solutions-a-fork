#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0134_gas_station.cpp"

std::vector<int> validStarts(const std::vector<int>& gas, const std::vector<int>& cost) {
    const int n = static_cast<int>(gas.size());
    std::vector<int> result;
    for (int start = 0; start < n; ++start) {
        int fuel = 0;
        bool valid = true;
        for (int step = 0; step < n; ++step) {
            const int station = (start + step) % n;
            fuel += gas[station];
            fuel -= cost[station];
            if (fuel < 0) { valid = false; break; }
        }
        if (valid) result.push_back(start);
    }
    return result;
}

int invoke(Solution& solution, std::vector<int>& gas, std::vector<int>& cost) {
    const auto originalGas = gas, originalCost = cost;
    const int result = solution.canCompleteCircuit(gas, cost);
    assert(gas == originalGas && cost == originalCost);
    return result;
}

void literal(Solution& solution, std::vector<int> gas, std::vector<int> cost, int expected) {
    assert(invoke(solution, gas, cost) == expected);
}

int main() {
    Solution solution;
    literal(solution, {1,2,3,4,5}, {3,4,5,1,2}, 3);
    literal(solution, {2,3,4}, {3,4,3}, -1);
    literal(solution, {0}, {0}, 0);
    literal(solution, {4}, {3}, 0);
    literal(solution, {3}, {4}, -1);
    literal(solution, {0,0,3}, {1,1,1}, 2);
    literal(solution, {2,0}, {1,1}, 0);
    literal(solution, {0,1,0}, {1,0,1}, -1);

    int contractCases = 0, robustnessCases = 0, combinations = 9;
    const int alphabet[] = {0,1,3};
    for (int n = 1; n <= 6; ++n, combinations *= 9) {
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::vector<int> gas(n), cost(n);
            for (int i = 0; i < n; ++i) {
                gas[i] = alphabet[encoded % 3]; encoded /= 3;
                cost[i] = alphabet[encoded % 3]; encoded /= 3;
            }
            const auto expected = validStarts(gas, cost);
            const int actual = invoke(solution, gas, cost);
            if (expected.empty()) assert(actual == -1);
            else assert(std::find(expected.begin(), expected.end(), actual) != expected.end());
            if (expected.size() <= 1) ++contractCases;
            else ++robustnessCases;
        }
    }
    assert(contractCases + robustnessCases == 597870);
    std::vector<int> gas(100000, 0), cost(100000, 0);
    gas.back() = 1; cost[99998] = 1;
    literal(solution, gas, cost, 99999);
    gas.assign(100000, 0); cost.assign(100000, 0);
    gas.front() = 10000; cost.back() = 10000;
    literal(solution, gas, cost, 0);
    literal(solution, std::vector<int>(100000, 0), std::vector<int>(100000, 10000), -1);
    // Multiple valid starts: additional robustness beyond the unique-answer contract.
    literal(solution, std::vector<int>(100000, 10000), std::vector<int>(100000, 0), 0);
    std::cout << contractCases << " contract arrays and " << robustnessCases
              << " multi-start robustness arrays, 8 literals and 4 length-100000 cases passed; inputs unchanged\n";
}
