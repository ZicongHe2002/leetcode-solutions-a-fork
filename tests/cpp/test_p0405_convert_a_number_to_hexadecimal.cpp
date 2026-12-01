#include <cassert>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "../../cpp/p0405_convert_a_number_to_hexadecimal.cpp"

std::string formattingOracle(int num) {
    std::ostringstream out;
    out << std::hex << static_cast<std::uint32_t>(num);
    return out.str();
}

int main() {
    Solution solution;
    const std::vector<std::pair<int,std::string>> cases{
        {0,"0"}, {26,"1a"}, {-1,"ffffffff"},
        {std::numeric_limits<int>::min(),"80000000"},
        {std::numeric_limits<int>::max(),"7fffffff"},
        {16,"10"}, {15,"f"}, {-16,"fffffff0"}, {-2147483647,"80000001"}
    };
    for (const auto& item : cases) assert(solution.toHex(item.first) == item.second);
    const auto check = [&](int n) { assert(solution.toHex(n) == formattingOracle(n)); };
    for (int n = -100000; n <= 100000; ++n) check(n);
    const int minimum = std::numeric_limits<int>::min();
    const int maximum = std::numeric_limits<int>::max();
    int boundaryChecks = 0;
    for (int bit = 0; bit < 32; ++bit) {
        for (long long sign : {-1LL,1LL}) {
            for (int delta = -1; delta <= 1; ++delta) {
                const long long candidate = sign*(1LL<<bit)+delta;
                if (candidate >= minimum && candidate <= maximum) {
                    check(static_cast<int>(candidate));
                    ++boundaryChecks;
                }
            }
        }
    }
    std::mt19937 rng(405);
    std::uniform_int_distribution<int> values(minimum,maximum);
    for (int trial = 0; trial < 5000; ++trial) check(values(rng));
    std::cout << "9 literals, 200001 dense integers, " << boundaryChecks
              << " signed binary-boundary checks and 5000 seeded inputs passed\n";
}
