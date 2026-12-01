# 717. 1-bit and 2-bit Characters — C++17

## Contract and algorithm

The array has 1 to 1000 binary entries and ends in zero. Tokens are `0`, `10`, and `11`. Determine whether the final zero is itself the one-bit token.

Count the consecutive ones immediately before the final zero, scanning backward from index n-2. Return true exactly when this count is even. The array is only read.

## Why suffix parity works

The run starts either at the beginning or just after a preceding zero. Every zero in a valid decoding ends a token: it is either `0` or the second bit of `10`. Thus the run begins at a token boundary regardless of how the earlier prefix was parsed. Starting there, every two consecutive ones form `11`. With an even number of ones, all are paired and the last zero remains a standalone `0`. With an odd number, one one remains and pairs with the last zero as `10`.

This covers all cases because the first bit uniquely determines token length: zero starts the one-bit token, and one starts a two-bit token. The promised trailing zero makes the stream decodable. For `[0]` the run is empty, so the result is true. `[1,0]` has an odd run and returns false, while `[1,1,0]` returns true. The loop uses a signed index so a length-one input starts at -1 and performs no access.

## Complexity

O(n) worst-case time and O(1) auxiliary space. More precisely, only the terminal run of ones and its possible preceding zero are examined. Input content is unchanged.

## Validation

Eight literal cases check both examples, length one, adjacent zeros, odd/even runs and a prefix ending in a two-bit token. All 65535 binary arrays of lengths 1 through 16 that end in zero are checked against a separate full-prefix dynamic-programming decoder. That oracle marks reachable token boundaries; the final zero is standalone exactly when its position is reachable. It does not use the suffix parity rule. Three length-1000 arrays cover all zeros and the longest odd/even trailing runs. All tests check input preservation.

The constant-false stub failed before implementation. The PR records the actual C++17 build and run on the final committed version. This does not claim a full repository test run or LeetCode Accepted status.

Problem: <https://leetcode.com/problems/1-bit-and-2-bit-characters/>
