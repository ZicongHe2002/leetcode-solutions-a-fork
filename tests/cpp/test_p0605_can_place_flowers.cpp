#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0605_can_place_flowers.cpp"

int countBits(int mask) {
    int count = 0;
    while (mask) {
        count += mask & 1;
        mask >>= 1;
    }
    return count;
}

int capacityOracle(int original, int size) {
    int best = 0;
    for (int final = 0; final < (1 << size); ++final) {
        if ((final & original) != original || (final & (final << 1))) continue;
        best = std::max(best, countBits(final) - countBits(original));
    }
    return best;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> bed, int requested, int capacity) {
        const auto original = bed;
        assert(solution.canPlaceFlowers(bed, requested) == (capacity >= requested));
        int added = 0;
        for (int i = 0; i < static_cast<int>(bed.size()); ++i) {
            assert(bed[i] == 0 || bed[i] == 1);
            assert(original[i] == 0 || bed[i] == 1);
            assert(i == 0 || bed[i] + bed[i - 1] <= 1);
            added += bed[i] - original[i];
        }
        assert(added == std::min(requested, capacity));
        if (requested == 0) assert(bed == original);
    };
    expect({1, 0, 0, 0, 1}, 1, 1);
    expect({1, 0, 0, 0, 1}, 2, 1);
    expect({0}, 1, 1);
    expect({1}, 0, 0);
    expect({1}, 1, 0);
    expect({0, 0}, 2, 1);
    expect({0, 0, 0}, 2, 2);
    expect({0, 0, 1, 0, 0}, 2, 2);
    int cases = 0;
    for (int size = 1; size <= 10; ++size) {
        for (int mask = 0; mask < (1 << size); ++mask) {
            if (mask & (mask << 1)) continue;
            std::vector<int> bed(size);
            for (int i = 0; i < size; ++i) bed[i] = (mask >> i) & 1;
            const int capacity = capacityOracle(mask, size);
            for (int requested = 0; requested <= size; ++requested) {
                expect(bed, requested, capacity);
                ++cases;
            }
        }
    }
    assert(cases == 3539);
    std::vector<int> large(20000);
    expect(large, 10000, 10000);
    expect(large, 10001, 10000);
    expect(large, 0, 10000);
    for (int i = 1; i < 20000; i += 2) large[i] = 1;
    expect(large, 1, 0);
    std::cout << "8 literal, " << cases << " final-superset oracle and 4 maximum-length cases passed\n";
}
