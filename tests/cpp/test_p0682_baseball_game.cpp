#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "../../cpp/p0682_baseball_game.cpp"

using Operations = std::vector<std::string>;

int main() {
    Solution solution;
    const auto expect = [&](Operations operations, int expected) {
        const auto original = operations;
        assert(solution.calPoints(operations) == expected);
        assert(operations == original);
    };
    expect({"5", "2", "C", "D", "+"}, 30);
    expect({"5", "-2", "4", "C", "D", "9", "+", "+"}, 27);
    expect({"1", "C"}, 0);
    expect({"-7"}, -7);
    expect({"0", "D", "+", "C"}, 0);
    expect({"5", "2", "C", "C", "-3"}, -3);
    int cases = 0;
    for (int a = -20; a <= 20; ++a) {
        for (int b = -20; b <= 20; ++b) {
            const auto first = std::to_string(a);
            const auto second = std::to_string(b);
            expect({first, second, "+"}, 2 * (a + b));
            expect({first, second, "C", "D"}, 3 * a);
            expect({first, second, "D", "+"}, a + 6 * b);
            expect({first, second, "+", "C"}, a + b);
            expect({first, second, "C", "C"}, 0);
            expect({first, "D", "D", "C"}, 3 * a);
            expect({first, second, "+", "D", "C", "+"}, 3 * a + 4 * b);
            expect({first, second, "C", std::to_string(-a)}, 0);
            cases += 8;
        }
    }
    assert(cases == 13448);
    expect(Operations(1000, "30000"), 30000000);
    expect(Operations(1000, "-30000"), -30000000);
    Operations blocks, cancel;
    for (int i = 0; i < 250; ++i) {
        for (const auto* token : {"30000", "D", "+", "C"}) blocks.emplace_back(token);
    }
    for (int i = 0; i < 500; ++i) {
        cancel.emplace_back("-30000");
        cancel.emplace_back("C");
    }
    expect(blocks, 22500000);
    expect(cancel, 0);
    Operations nearLimit(16, "D");
    nearLimit[0] = "30000";
    expect(nearLimit, 1966050000);
    nearLimit[0] = "-30000";
    expect(nearLimit, -1966050000);
    std::cout << "6 literal, " << cases << " algebraic-template and 6 limit cases passed\n";
}
