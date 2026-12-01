#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0415_add_strings.cpp"

int main() {
    Solution solution;
    const auto expect = [&](const std::string& left, const std::string& right,
                            const std::string& expected) {
        assert(solution.addStrings(left, right) == expected);
    };
    expect("11", "123", "134");
    expect("456", "77", "533");
    expect("0", "0", "0");
    expect("9", "1", "10");
    expect("999", "1", "1000");
    expect("1", "999", "1000");
    expect("1000", "9", "1009");
    expect("500", "500", "1000");

    int pairs = 0;
    for (int left = 0; left < 400; ++left) {
        for (int right = 0; right < 400; ++right) {
            // Native arithmetic is only the independent bounded test oracle.
            expect(std::to_string(left), std::to_string(right),
                   std::to_string(left + right));
            ++pairs;
        }
    }
    const std::string nines(10000, '9');
    const std::string power = "1" + std::string(9999, '0');
    expect(nines, "1", "1" + std::string(10000, '0'));
    expect(nines, nines, "1" + std::string(9999, '9') + "8");
    expect(power, power, "2" + std::string(9999, '0'));
    expect(power, "1", "1" + std::string(9998, '0') + "1");
    expect("0", nines, nines);
    std::cout << "8 literal, " << pairs
              << " bounded arithmetic oracle and 5 maximum-length cases passed\n";
}
