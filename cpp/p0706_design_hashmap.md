# 706. Design HashMap — C++17

## Contract

Implement `MyHashMap` without a built-in hash-table library. Keys and values are integers from zero through one million, and an object receives at most 10000 operations. `put` inserts or overwrites a value, `get` returns that value or -1 for absence, and `remove` deletes a mapping if it exists. Nonnegative values make -1 an unambiguous absence result.

## Separate chaining

Keep 1009 lists in a vector and choose a bucket with `key % 1009`. Each list contains key/value pairs. Search that bucket for the exact key before changing anything: `put` updates an existing pair or appends a new one; `get` returns the matched value; `remove` erases the matched node and returns. Vector, list, and pair provide storage; the implementation uses no built-in hash map.

The invariant is that each present key appears exactly once in its designated bucket with its current value. Initially all buckets are empty. Updating an existing key preserves its uniqueness; appending happens only after a complete unsuccessful search, so it cannot create a duplicate. Removal erases only an exact key match and leaves every other mapping unchanged. These facts preserve the invariant, so lookup finds exactly the stored value or reports absence. Every instance owns its own buckets.

Collision example: keys 0, 1009, 2018 and 3027 all enter bucket zero. Their full keys still distinguish them. Updating 1009 and removing 2018 must preserve the values under 0 and 3027. Repeated removal of a missing key has no effect; removing and reinserting a key creates one mapping again.

## Complexity

Let B = 1009, n be the number of stored mappings, and k be the size of the selected bucket. Construction takes O(B) time and storage. Each operation takes worst-case O(1 + k), including constant-time list insertion or deletion after a search; auxiliary storage is O(B + n). In the worst case k can be n, giving O(n + 1) per operation. A fixed modulus does not guarantee uniform distribution or worst-case constant time. This design saves the allocation of one slot for every possible key but pays for list nodes and collisions.

## Validation

The standalone test includes the example, updates to zero, maximum keys and values, missing-key deletion, colliding keys removed from different list positions, reinsertion and object isolation. Four fixed-seed 10000-operation traces compare queried results with a `std::map<int,int>` reference; keys mix a colliding pool, general-domain values and endpoints. A further 10000-call trace checks overwrite-to-zero, deletion and repeated deletion. The reference map is used only in tests.

The no-op/always-minus-one stub failed the initial positive lookup before implementation. The PR records compilation and execution of the exact final commit. No full-repository test run or LeetCode submission is claimed.

Problem: <https://leetcode.com/problems/design-hashmap/>
