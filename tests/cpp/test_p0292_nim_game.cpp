#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

#include "../../cpp/p0292_nim_game.cpp"

int main() {
    Solution solution;
    const std::vector<std::pair<int,bool>> cases{
        {1,true}, {2,true}, {3,true}, {4,false}, {5,true},
        {6,true}, {7,true}, {8,false}, {9,true}, {10,true},
        {2147483644,false}, {2147483645,true},
        {2147483646,true}, {2147483647,true}
    };
    for (const auto& item : cases) assert(solution.canWinNim(item.first) == item.second);
    // Reconstruct game outcomes from legal moves, without the remainder rule.
    std::vector<bool> winning(100001,false);
    for (int stones = 1; stones <= 100000; ++stones) {
        for (int take = 1; take <= 3 && take <= stones; ++take)
            if (!winning[stones-take]) winning[stones] = true;
        assert(solution.canWinNim(stones) == winning[stones]);
    }
    std::cout << "14 literal cases and 100000 legal-move DP comparisons passed\n";
}
