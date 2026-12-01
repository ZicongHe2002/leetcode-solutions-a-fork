# 705. Design HashSet — C++17

## Contract and choice

Implement `MyHashSet` with `add`, `remove`, and `contains`, without using a built-in hash-table library. Keys are integers in `[0, 1000000]`; each object receives at most 10000 calls. Repeated additions keep one member, and removing a missing key is a no-op. This design uses the specified bounded key domain directly rather than computing hashes.

## Algorithm and invariant

Allocate a byte vector of 1000001 zeroes for each object. Entry `present[k]` equals one exactly when key `k` is in that object's set. `add` writes one, `remove` writes zero, and `contains` tests the entry. The vector is ordinary storage, not a built-in set or hash table.

Initially every entry is zero, representing the empty set. An addition changes only its key to present, preserving all other memberships; doing so twice leaves it present. A removal similarly changes only its key to absent, including when it was already absent. Thus every mutation preserves the invariant, and every lookup returns the specified membership. Each object owns its vector, so operations cannot leak into a different instance.

## Complexity and boundaries

For domain size `U = 1000001`, construction takes O(U) time and storage; every operation takes worst-case O(1) time. The fixed allocation trades memory proportional to the key domain for simple worst-case lookups, rather than storage proportional to the number of inserted keys. The valid endpoint keys zero and one million index allocated entries. Inputs outside the given key domain are outside the problem contract.

## Validation

The independent C++ test checks the sample behavior, missing keys, repeated add/remove, both domain endpoints and separate instances. Four fixed seeds each generate 10000 operations, comparing lookup results against a `std::set<int>` reference (used only in tests). Another 10000-call trace repeatedly adds, queries, removes and queries. Seeds are 1, 42, 20261201 and 0xffffffff; generated keys emphasize repeated small pools and endpoint values.

The no-op/always-false implementation failed the first positive membership assertion before the implementation was written. The final committed version is compiled and executed separately using C++17 with warnings enabled; the PR records the actual result. This is a focused test, not a run of the whole repository suite. No LeetCode submission or Accepted result is claimed.

Problem: <https://leetcode.com/problems/design-hashset/>
