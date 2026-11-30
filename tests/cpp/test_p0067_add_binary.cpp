#include "../../cpp/p0067_add_binary.cpp"
#include <bitset>
#include <cassert>
#include <iostream>
#include <string>

// Native arithmetic and fixed-width formatting do not reuse the string adder.
std::string nativeBinary(unsigned value) {
    if (value == 0) return "0";
    const auto bits = std::bitset<32>(value).to_string();
    return bits.substr(bits.find('1'));
}

void check(Solution& solution, const std::string& a, const std::string& b,
           const std::string& expected) {
    assert(solution.addBinary(a, b) == expected);
    assert(solution.addBinary(b, a) == expected);
}

int main() {
    Solution solution;
    check(solution, "0", "0", "0");
    check(solution, "1", "0", "1");
    check(solution, "1", "1", "10");
    check(solution, "10", "1", "11");
    check(solution, "11", "1", "100");
    check(solution, "1001", "11", "1100");
    check(solution, "101", "101", "1010");
    check(solution, "111", "1010", "10001");
    for (unsigned a = 0; a < 256; ++a) {
        for (unsigned b = 0; b < 256; ++b) {
            assert(solution.addBinary(nativeBinary(a), nativeBinary(b)) ==
                   nativeBinary(a + b));
        }
    }
    const std::string ones(10000, '1');
    const std::string power = "1" + std::string(9999, '0');
    check(solution, ones, "1", "1" + std::string(10000, '0'));
    check(solution, ones, ones, ones + "0");
    check(solution, ones, "0", ones);
    check(solution, power, power, "1" + std::string(10000, '0'));
    check(solution, power.substr(0, 9999) + "1", "1",
          "1" + std::string(9997, '0') + "10");
    std::cout << "65536 native-addition oracle pairs, 8 literal and 5 length-10000 cases passed\n";
}
