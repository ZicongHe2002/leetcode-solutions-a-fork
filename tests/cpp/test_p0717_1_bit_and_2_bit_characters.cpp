#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0717_1_bit_and_2_bit_characters.cpp"

bool reference(const std::vector<int>& bits) {
    const int n = static_cast<int>(bits.size());
    std::vector<bool> reachable(n + 1, false);
    reachable[0] = true;
    for (int i = 0; i < n; ++i) {
        if (!reachable[i]) continue;
        if (bits[i] == 0) reachable[i + 1] = true;
        else if (i + 1 < n) reachable[i + 2] = true;
    }
    assert(reachable[n]);
    return reachable[n - 1];
}

void check(std::vector<int> bits, bool expected) {
    const auto original = bits;
    Solution solution;
    assert(solution.isOneBitCharacter(bits) == expected);
    assert(bits == original);
}

int main() {
    check({1, 0, 0}, true);
    check({1, 1, 1, 0}, false);
    check({0}, true);
    check({1, 0}, false);
    check({0, 0}, true);
    check({1, 1, 0}, true);
    check({0, 1, 0}, false);
    check({1, 0, 1, 1, 0}, true);
    int count = 0;
    for (int n = 1; n <= 16; ++n) {
        for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
            std::vector<int> bits(n, 0);
            for (int i = 0; i + 1 < n; ++i) bits[i] = (mask >> i) & 1;
            check(bits, reference(bits));
            ++count;
        }
    }
    assert(count == 65535);
    check(std::vector<int>(1000, 0), true);
    std::vector<int> longRun(1000, 1);
    longRun.back() = 0;
    check(longRun, false);
    longRun.front() = 0;
    check(longRun, true);
    std::cout << "8 literals, 65535 complete-decoder cases and 3 length-1000 cases passed\n";
}
