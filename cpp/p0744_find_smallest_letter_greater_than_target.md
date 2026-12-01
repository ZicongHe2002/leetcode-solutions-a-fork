# 744. Find Smallest Letter Greater Than Target — C++17

## Contract and algorithm

The array contains 2 to 10000 sorted lowercase English letters, with at least two distinct characters. Find its smallest letter strictly greater than the lowercase target. If no letter qualifies, return the first array element.

Binary-search the half-open index interval [left,right), initially [0,n). If the middle letter is less than or equal to the target, advance left past it. Otherwise retain the middle as a possible answer by setting right to middle. When both bounds meet, they indicate the first strictly greater letter or n when there is none. Wrap to the first letter only in that latter case.

## Correctness and boundaries

Maintain that every index before left has a letter at most the target, while every index at or after right has a letter greater than the target. Sorted order lets a comparison at middle establish the appropriate property for the whole discarded region. Neither update discards the first greater letter. Each iteration strictly shortens the unknown interval, so it terminates. At termination, left is exactly the first qualifying index, hence its character is the smallest possible answer. If left equals n, every letter is at most the target and the specified wraparound applies.

The `<=` branch is essential for duplicates: for `[a,a,c]` and target `a`, both copies of `a` must be skipped. Equality with the maximum also wraps, because the relation is strict. The input is nonempty, so the fallback access is valid. The midpoint expression stays in range and is accessed only while the interval is nonempty.

## Complexity

O(log n) time and O(1) auxiliary space. The array is read without modification.

## Validation

Ten literal cases check targets below, between, equal to and above array letters, duplicates and two-element arrays. All 960 sorted arrays of lengths 2 through 10 over {a,c,m,z} with at least two distinct values are checked for all 26 targets, giving 24960 comparisons against a separate linear-scan oracle. Two length-10000 arrays with large duplicate runs are also checked for all targets, for 52 additional cases. Every check verifies input preservation.

The front-element-only stub failed before implementation. The PR records the actual build and run on the final committed version. No full-repository test execution or LeetCode submission is claimed.

Problem: <https://leetcode.com/problems/find-smallest-letter-greater-than-target/>
