#include <cassert>
#include <climits>
#include <initializer_list>
#include <iostream>

#include "../../cpp/p0374_guess_number_higher_or_lower.cpp"

namespace {
int hidden;
int upper;
int calls;
int budget;
}

int guess(int number) {
    assert(number >= 1 && number <= upper);
    assert(++calls <= budget);
    return number > hidden ? -1 : (number < hidden ? 1 : 0);
}

void check(int n, int pick) {
    hidden = pick;
    upper = n;
    calls = 0;
    budget = 0;
    for (unsigned int remaining = static_cast<unsigned int>(n); remaining; remaining >>= 1) {
        ++budget;
    }
    assert(Solution().guessNumber(n) == pick);
    assert(calls <= budget);
}

int main() {
    check(10, 6);
    check(1, 1);
    check(2, 1);
    check(2, 2);
    check(100, 73);
    int exhaustive = 0;
    for (int n = 1; n <= 200; ++n) {
        for (int pick = 1; pick <= n; ++pick) {
            check(n, pick);
            ++exhaustive;
        }
    }
    int extremes = 0;
    for (int bit = 1; bit <= 30; ++bit) {
        const int n = 1 << bit;
        check(n, 1);
        check(n, n / 2);
        check(n, n);
        extremes += 3;
    }
    for (int pick : {1, 2, INT_MAX / 2, INT_MAX - 1, INT_MAX}) {
        check(INT_MAX, pick);
        ++extremes;
    }
    std::cout << "5 literal, " << exhaustive << " exhaustive and " << extremes
              << " boundary games passed with bounded queries\n";
}
