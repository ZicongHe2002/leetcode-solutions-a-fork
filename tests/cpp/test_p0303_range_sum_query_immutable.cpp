#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0303_range_sum_query_immutable.cpp"

int directSum(const std::vector<int>& nums, int left, int right) {
    int sum = 0;
    for (int i = left; i <= right; ++i) sum += nums[i];
    return sum;
}

void checkAllRanges(std::vector<int> nums) {
    const auto before = nums;
    NumArray query(nums);
    for (int left = 0; left < static_cast<int>(nums.size()); ++left)
        for (int right = left; right < static_cast<int>(nums.size()); ++right)
            assert(query.sumRange(left,right) == directSum(before,left,right));
    assert(nums == before);
}

int main() {
    std::vector<int> example{-2,0,3,-5,2,-1};
    NumArray query(example);
    assert(query.sumRange(0,2) == 1);
    assert(query.sumRange(2,5) == -1);
    assert(query.sumRange(0,5) == -3);
    int arrays = 0;
    int combinations = 1;
    for (int length = 1; length <= 6; ++length) {
        combinations *= 5;
        for (int code = 0; code < combinations; ++code) {
            int remaining = code;
            std::vector<int> nums(length);
            for (int& value : nums) { value = remaining % 5 - 2; remaining /= 5; }
            checkAllRanges(nums);
            ++arrays;
        }
    }
    assert(arrays == 19530);
    std::vector<int> positive(10000,100000), negative(10000,-100000);
    NumArray positiveQuery(positive), negativeQuery(negative);
    assert(positiveQuery.sumRange(0,9999) == 1000000000);
    assert(negativeQuery.sumRange(0,9999) == -1000000000);
    assert(positiveQuery.sumRange(9999,9999) == 100000);
    assert(negativeQuery.sumRange(0,0) == -100000);
    std::vector<int> alternating(10000);
    for (int i = 0; i < 10000; ++i) alternating[i] = i % 2 == 0 ? 100000 : -100000;
    const auto before = alternating;
    NumArray repeated(alternating);
    for (int left = 0; left < 10000; ++left)
        assert(repeated.sumRange(left,9999) == directSum(before,left,9999));
    assert(alternating == before);
    std::cout << "3 literal queries, all ranges of 19530 arrays, 3 maximum arrays and 10000 repeated queries passed\n";
}
