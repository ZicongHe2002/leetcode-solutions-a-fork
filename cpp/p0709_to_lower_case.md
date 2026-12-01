# 709. To Lower Case — C++17

## Contract and algorithm

The input contains 1 to 100 printable ASCII characters. Return a string in which uppercase English letters become their lowercase equivalents and every other character remains unchanged.

Scan the owned string argument. Only when a character lies in the inclusive range `'A'` through `'Z'`, add the ASCII offset `'a' - 'A'`. Leave spaces, punctuation, digits and existing lowercase letters untouched. This follows the specified ASCII contract and is not a Unicode or locale-dependent case conversion routine.

## Correctness

Before each iteration, the processed prefix has exactly the required conversion and the remaining suffix equals the input. In ASCII, the uppercase letters occupy a contiguous range and the lowercase letters have the same order at a constant offset. The range check therefore changes precisely the uppercase letters, and adding the offset produces the matching lowercase letter. All other characters are preserved. This extends the invariant by one character, and after the final iteration the entire string is correct.

Checking the range matters: unconditionally modifying a character's case bit would also change punctuation. For example, `@` and `[` must be preserved. The endpoints `A` and `Z` are included. The caller's string is unchanged because the method takes it by value.

## Complexity

Time is O(n) for n input characters. The conversion loop uses O(1) auxiliary storage beyond the owned string; the input/result buffer itself occupies O(n) space. Passing an lvalue incurs the string copy implied by the required value-parameter interface.

## Validation

The standalone test covers eight literal cases including mixed punctuation, spaces, both uppercase endpoints and length 100. It checks all 95 printable ASCII characters individually, all 9025 ordered pairs, the entire printable character sequence, and 1000 deterministic strings with lengths 1 through 100. Expected values come from a separate explicit alphabet lookup, not the implementation's range-and-offset rule. Every case also checks input preservation and idempotence.

An identity stub first failed the conversion assertion. Compilation and execution on the final committed version are recorded in the PR. This is a focused test; the full repository suite and LeetCode judge were not run.

Problem: <https://leetcode.com/problems/to-lower-case/>
