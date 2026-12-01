# 724. Find Pivot Index — C++17

## Contract

For 1 to 10000 integers, each in [-1000, 1000], return the leftmost index whose strictly-left and strictly-right sums agree. An empty side contributes zero; the element at the candidate index belongs to neither sum. Return -1 if no index qualifies.

## Two passes and proof

First compute `total`. During a left-to-right second pass, keep `left`, the sum strictly before index i. The right sum is exactly `total - left - nums[i]`. Compare the two before adding `nums[i]` to `left`. Return at the first equality.

Initially `left = 0`, which is the empty prefix before index zero. If the current index is not returned, adding its element makes `left` the correct prefix for the next index. By induction the invariant holds at every comparison. The total partitions into the left prefix, the candidate and the right suffix, so the equality test is necessary and sufficient. Increasing-index traversal returns the leftmost match; exhausting every index proves there is no pivot.

The rule applies unchanged to negative numbers because it uses exact sum identities, not monotonicity. At either edge the missing side is zero. A single element always has pivot zero. An all-zero array has many valid pivots, so returning the first matters. For `[1,-1,2]`, the last index is valid because the two preceding entries cancel.

## Complexity and arithmetic

Two linear scans take O(n) time and O(1) auxiliary space; the input is unchanged. The constraints bound the absolute sum by 10000000, which fits in a 32-bit signed integer. The implementation nevertheless uses `long long` for both accumulators and the subtraction, avoiding narrower intermediate sums.

## Validation

Nine literal cases cover examples, negative values, no match, several matches, singleton and edge pivots. A separate reference sums both sides explicitly for every candidate; all 97655 arrays of lengths 1 through 7 over {-2,-1,0,1,2} are compared with it. Five near-limit cases cover 10000 zeros, 10000 positive maximum values, 9999 negative minimum values and pivots at either end of length-10000 arrays. Every case checks that the input is unchanged.

The always-minus-one stub failed before implementation. The final-commit compilation and execution results are recorded in the PR. No full-repository suite or LeetCode judge run is claimed. The statement notes equivalence to problem 1991; this repository did not already contain a C++ implementation of that equivalent problem when this contribution was prepared.

Problem: <https://leetcode.com/problems/find-pivot-index/>
