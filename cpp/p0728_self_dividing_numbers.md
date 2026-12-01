# 728. Self Dividing Numbers — C++17

## Contract and algorithm

The bounds satisfy `1 <= left <= right <= 10000`. Return every integer in the inclusive interval that has no zero digit and is divisible by each of its decimal digits.

Visit candidates from left to right. For each, retain the original value and inspect digits using a separate `remaining` copy. Take the last digit with remainder modulo ten, reject zero or a digit that does not divide the original value, then remove that digit by division by ten. Append the candidate if every digit passes.

## Correctness and safety

At each digit-loop iteration, `remaining` contains exactly the unexamined leading digits, and every removed digit is nonzero and divides the original candidate. A failing digit disproves the definition immediately. Otherwise removing one digit preserves the invariant. Positive candidates have at least one digit, and repeated division reaches zero after all digits have passed. Acceptance is therefore equivalent to the definition.

The divisibility check always uses the original value, not the shrinking copy. For example, 128 must be checked against digits 8, 2 and 1 using 128 every time. The condition checks `digit == 0` first, so C++ short-circuit evaluation prevents remainder by zero. Values such as 10 and 10000 are rejected. Incrementing the maximum candidate reaches only 10001, within integer range.

The outer loop visits every in-range value exactly once in increasing order and includes both endpoints. Appending exactly the accepted candidates produces a sorted list without duplicates or omissions.

## Complexity

Let W = right - left + 1 and D be the number of decimal digits in right. Time is O(W D). Auxiliary space excluding the returned list is O(1); the output occupies O(K) space for K accepted candidates. Within the stated constraints D is at most five.

## Validation

Nine literal cases cover the examples, a valid multi-digit singleton, a non-divisible singleton, embedded zeros, interval endpoints and the largest input. A separate oracle inspects characters of the decimal string rather than using numeric digit extraction. Tests compare every one of the 10000 legal singleton inputs, all 5050 intervals within [1,100], and the entire interval [1,10000]. Vector equality also checks order and duplicate-free output.

The empty-result stub failed before implementation. The PR records actual compilation and execution on the final committed version. No full-repository test run or LeetCode submission is claimed.

Problem: <https://leetcode.com/problems/self-dividing-numbers/>
