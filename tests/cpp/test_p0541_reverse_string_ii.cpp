#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0541_reverse_string_ii.cpp"

std::string sourceIndexOracle(const std::string& text, int k) {
    const int size = static_cast<int>(text.size());
    std::string result(size, ' ');
    for (int index = 0; index < size; ++index) {
        const int block = (index / (2 * k)) * (2 * k);
        const int width = std::min(k, size - block);
        const int offset = index - block;
        const int source = offset < width ? block + width - 1 - offset : index;
        result[index] = text[source];
    }
    return result;
}

int main() {
    Solution solution;
    const auto expect = [&](const std::string& text, int k, const std::string& expected) {
        assert(solution.reverseStr(text, k) == expected);
    };
    expect("abcdefg", 2, "bacdfeg");
    expect("abcd", 2, "bacd");
    expect("abcdef", 3, "cbadef");
    expect("abcdefgh", 3, "cbadefhg");
    expect("abcdef", 10, "fedcba");
    expect("z", 1, "z");
    expect("abcdef", 1, "abcdef");
    int cases = 0;
    for (int length = 1; length <= 12; ++length) {
        for (int mask = 0; mask < (1 << length); ++mask) {
            std::string text(length, 'a');
            for (int index = 0; index < length; ++index) {
                if ((mask >> index) & 1) text[index] = 'b';
            }
            for (int k = 1; k <= 14; ++k) {
                expect(text, k, sourceIndexOracle(text, k));
                ++cases;
            }
        }
    }
    assert(cases == 114660);
    int boundaryCases = 0;
    for (int length = 1; length <= 100; ++length) {
        std::string text(length, 'a');
        for (int index = 0; index < length; ++index) text[index] += index % 26;
        for (int k = 1; k <= 110; ++k) {
            expect(text, k, sourceIndexOracle(text, k));
            ++boundaryCases;
        }
    }
    assert(boundaryCases == 11000);
    std::string large(10000, 'a');
    for (int index = 0; index < 10000; ++index) large[index] += index % 26;
    for (int k : {1, 2, 4999, 5000, 5001, 10000}) expect(large, k, sourceIndexOracle(large, k));
    std::cout << "7 literal, " << cases << " binary-string, " << boundaryCases
              << " boundary and 6 maximum-length cases passed\n";
}
