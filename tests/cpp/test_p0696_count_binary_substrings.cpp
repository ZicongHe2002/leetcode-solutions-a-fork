#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0696_count_binary_substrings.cpp"

int substringOracle(const std::string& text) {
    int count = 0;
    for (int left = 0; left < static_cast<int>(text.size()); ++left) {
        for (int right = left + 1; right < static_cast<int>(text.size()); ++right) {
            int zeros = 0;
            int ones = 0;
            int changes = 0;
            for (int i = left; i <= right; ++i) {
                zeros += text[i] == '0';
                ones += text[i] == '1';
                if (i > left && text[i] != text[i - 1]) ++changes;
            }
            if (zeros == ones && changes == 1) ++count;
        }
    }
    return count;
}

int main() {
    Solution solution;
    const auto expect = [&](const std::string& text, int expected) {
        assert(solution.countBinarySubstrings(text) == expected);
    };
    expect("00110011", 6);
    expect("10101", 4);
    expect("000", 0);
    expect("01", 1);
    expect("0011", 2);
    expect("00011", 2);
    expect("110001111", 5);
    expect("010", 2);
    int cases = 0;
    for (int length = 1; length <= 13; ++length) {
        for (int mask = 0; mask < (1 << length); ++mask) {
            std::string text(length, '0');
            for (int i = 0; i < length; ++i) text[i] = static_cast<char>('0' + ((mask >> i) & 1));
            expect(text, substringOracle(text));
            ++cases;
        }
    }
    assert(cases == 16382);
    expect(std::string(100000, '0'), 0);
    expect(std::string(50000, '0') + std::string(50000, '1'), 50000);
    std::string alternating;
    for (int i = 0; i < 50000; ++i) alternating += "01";
    expect(alternating, 99999);
    expect(std::string(25000, '0') + std::string(50000, '1') + std::string(25000, '0'), 50000);
    std::cout << "8 literal, " << cases << " substring-oracle and 4 maximum-length cases passed\n";
}
