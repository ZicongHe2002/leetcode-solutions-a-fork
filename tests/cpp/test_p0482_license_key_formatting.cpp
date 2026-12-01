#include <cassert>
#include <cctype>
#include <iostream>
#include <string>

#include "../../cpp/p0482_license_key_formatting.cpp"

std::string leftGroupingOracle(const std::string& text, int k) {
    std::string clean;
    for (unsigned char character : text) {
        if (character != '-') clean.push_back(static_cast<char>(std::toupper(character)));
    }
    if (clean.empty()) return "";
    const int length = static_cast<int>(clean.size());
    const int first = length % k == 0 ? k : length % k;
    std::string result = clean.substr(0, first);
    for (int index = first; index < length; index += k) {
        result += '-';
        result += clean.substr(index, k);
    }
    return result;
}

int main() {
    Solution solution;
    const auto expect = [&](const std::string& text, int k, const std::string& expected) {
        assert(solution.licenseKeyFormatting(text, k) == expected);
    };
    expect("5F3Z-2e-9-w", 4, "5F3Z-2E9W");
    expect("2-5g-3-J", 2, "2-5G-3J");
    expect("---", 3, "");
    expect("a", 1, "A");
    expect("--a--b--", 1, "A-B");
    expect("abc", 10, "ABC");
    expect("abcd", 2, "AB-CD");
    expect("ab-c", 1, "A-B-C");

    const char alphabet[] = {'a', '1', '-'};
    int cases = 0;
    int combinations = 1;
    for (int length = 1; length <= 7; ++length) {
        combinations *= 3;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            int remaining = encoding;
            std::string text(length, 'a');
            for (char& character : text) {
                character = alphabet[remaining % 3];
                remaining /= 3;
            }
            for (int k = 1; k <= 5; ++k) {
                expect(text, k, leftGroupingOracle(text, k));
                ++cases;
            }
        }
    }
    assert(cases == 16395);

    expect(std::string(100000, '-'), 10000, "");
    const std::string repeated(100000, 'a');
    expect(repeated, 1, leftGroupingOracle(repeated, 1));
    expect(repeated, 10000, leftGroupingOracle(repeated, 10000));
    std::string mixed;
    for (int index = 0; index < 20000; ++index) mixed += "a1b2-";
    expect(mixed, 10, leftGroupingOracle(mixed, 10));
    std::cout << "8 literal, " << cases
              << " left-grouping oracle and 4 maximum-length cases passed\n";
}
