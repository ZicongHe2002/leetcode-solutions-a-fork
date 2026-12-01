#include <algorithm>
#include <array>
#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../../cpp/p0401_binary_watch.cpp"

std::vector<std::string> actualTimes(int count) {
    Solution solution;
    auto actual = solution.readBinaryWatch(count);
    std::sort(actual.begin(),actual.end());
    return actual;
}

int main() {
    assert((actualTimes(0) == std::vector<std::string>{"0:00"}));
    const std::vector<std::string> one{
        "0:01","0:02","0:04","0:08","0:16","0:32","1:00","2:00","4:00","8:00"
    };
    assert(actualTimes(1) == one);
    std::array<std::vector<std::string>,11> expected;
    for (int mask = 0; mask < 1024; ++mask) {
        int hours = 0, minutes = 0, lit = 0;
        for (int led = 0; led < 10; ++led) {
            if (mask & (1<<led)) {
                ++lit;
                if (led < 4) hours += 1<<led;
                else minutes += 1<<(led-4);
            }
        }
        if (hours < 12 && minutes < 60) {
            std::ostringstream formatted;
            formatted << hours << ':' << std::setfill('0') << std::setw(2) << minutes;
            expected[lit].push_back(formatted.str());
        }
    }
    std::size_t total = 0;
    for (int count = 0; count <= 10; ++count) {
        std::sort(expected[count].begin(),expected[count].end());
        const auto actual = actualTimes(count);
        assert(actual == expected[count]);
        total += actual.size();
    }
    assert(total == 720);
    std::cout << "2 literal result sets and all 11 LED counts passed against 1024 LED patterns; 720 valid times accounted for\n";
}
