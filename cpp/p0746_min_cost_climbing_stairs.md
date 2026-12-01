# 746. Min Cost Climbing Stairs — C++17

## State and recurrence

There are 2 to 1000 steps with costs from 0 to 999. You may start at index 0 or 1, pay a step's cost when leaving it, and advance one or two positions. The top is position n, immediately beyond the array.

Let dp[i] be the minimum cost to arrive at position i before paying anything there. Starting positions are free, so dp[0] = dp[1] = 0. For i from 2 through n:

`dp[i] = min(dp[i-1] + cost[i-1], dp[i-2] + cost[i-2])`.

Retain only the preceding two states. Compute the new state before shifting them, and return dp[n]. No cost is indexed at n; the top has no fee.

## Correctness

The initial states correctly represent the two allowed starts. Every route to i has a last jump from either i-1 or i-2, paying the fee at that predecessor. By induction, the stored predecessor states are their minimum arrival costs. Adding the required departure fee gives the cheapest route for each possible last jump, and taking their minimum therefore gives dp[i]. The two choices cover every possible route. After processing n, the result is exactly the minimum cost to reach the top.

For two steps, the recurrence returns the cheaper start's cost. Zero fees and equal choices need no special handling. For `[10,15,20]`, starting at the second step and leaving directly for the top costs 15; charging a nonexistent fee at the top would be incorrect.

## Complexity and arithmetic

O(n) time and O(1) auxiliary space, with the input unchanged. A route never needs to revisit a step, so a path pays at most 1000 fees of at most 999, bounded by 999000; the integer arithmetic is safe on the judge's 32-bit `int` platform. The implementation uses two rolling values rather than storing the full dp array.

## Validation

Eight literal cases cover both examples, two-element arrays, zero costs, ties and maximum fees. All 9837 arrays of lengths 2 through 8 over costs {0,1,7} are compared against an independent depth-first enumeration of every one-step/two-step path from both starts. That oracle accumulates paid costs along complete paths without dynamic programming. Four near-limit cases include lengths 999 and 1000, maximum costs, all zeros and alternating zero/maximum costs. All cases verify input preservation.

The constant-zero stub failed before implementation. The PR records actual compilation and execution on the final committed version. The full repository suite and LeetCode judge were not run.

Problem: <https://leetcode.com/problems/min-cost-climbing-stairs/>
