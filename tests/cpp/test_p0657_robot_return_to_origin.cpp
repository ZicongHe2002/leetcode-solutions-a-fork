#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0657_robot_return_to_origin.cpp"

bool countsOracle(const std::string& moves) {
    return std::count(moves.begin(), moves.end(), 'U') == std::count(moves.begin(), moves.end(), 'D')
        && std::count(moves.begin(), moves.end(), 'L') == std::count(moves.begin(), moves.end(), 'R');
}

int main() {
    Solution solution;
    const auto expect = [&](const std::string& moves, bool expected) {
        assert(solution.judgeCircle(moves) == expected);
    };
    expect("UD", true);
    expect("LL", false);
    expect("LR", true);
    expect("URDL", true);
    expect("U", false);
    expect("UDR", false);
    expect("UUDDLLRR", true);
    const std::string directions = "UDLR";
    int cases = 0;
    int combinations = 1;
    for (int length = 1; length <= 7; ++length) {
        combinations *= 4;
        for (int code = 0; code < combinations; ++code) {
            int remaining = code;
            std::string moves(length, 'U');
            for (char& move : moves) {
                move = directions[remaining % 4];
                remaining /= 4;
            }
            expect(moves, countsOracle(moves));
            ++cases;
        }
    }
    assert(cases == 21844);
    expect(std::string(10000, 'U') + std::string(10000, 'D'), true);
    expect(std::string(20000, 'U'), false);
    std::string diagonal, loops;
    for (int i = 0; i < 10000; ++i) diagonal += "UR";
    for (int i = 0; i < 5000; ++i) loops += "UDLR";
    expect(diagonal, false);
    expect(loops, true);
    std::cout << "7 literal, " << cases << " direction-count oracle and 4 maximum-length cases passed\n";
}
