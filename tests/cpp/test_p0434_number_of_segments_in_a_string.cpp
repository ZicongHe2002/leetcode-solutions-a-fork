#include <cassert>
#include <iostream>
#include <locale>
#include <sstream>
#include <string>

#include "../../cpp/p0434_number_of_segments_in_a_string.cpp"

int tokenOracle(const std::string& text) {
    std::istringstream stream(text);
    stream.imbue(std::locale::classic());
    std::string token;
    int count = 0;
    while (stream >> token) ++count;
    return count;
}

int main() {
    Solution solution;
    const auto expect = [&](const std::string& text, int expected) {
        assert(solution.countSegments(text) == expected);
    };
    expect("Hello, my name is John", 5);
    expect("", 0);
    expect("   ", 0);
    expect("Hello", 1);
    expect(" a ", 1);
    expect("a  b", 2);
    expect("a,b", 1);
    expect("a, b", 2);
    expect("! @#$", 2);

    const char alphabet[] = {'a', ' ', '!'};
    int exhaustive = 0;
    int combinations = 1;
    for (int length = 0; length <= 8; ++length) {
        if (length > 0) combinations *= 3;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            int remaining = encoding;
            std::string text(length, 'a');
            for (char& character : text) {
                character = alphabet[remaining % 3];
                remaining /= 3;
            }
            expect(text, tokenOracle(text));
            ++exhaustive;
        }
    }
    assert(exhaustive == 9841);

    expect(std::string(300, ' '), 0);
    expect(std::string(300, 'a'), 1);
    std::string alternating;
    for (int index = 0; index < 150; ++index) alternating += "a ";
    expect(alternating, 150);
    expect(std::string(149, ' ') + "x" + std::string(150, ' '), 1);
    std::cout << "9 literal, " << exhaustive
              << " token-oracle and 4 maximum-length cases passed\n";
}
