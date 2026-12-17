## Membership and algebra

Python `set` supplies `add`, `discard`, `remove`, `pop`, `clear`, `update` and set operations. `discard` ignores a missing entry, `remove` raises `KeyError`, and `pop` removes an arbitrary member and raises on emptiness. `|`, `&`, `-` and `^` express union, intersection, difference and symmetric difference. Method forms accept general iterables. `issubset`, `issuperset` and `isdisjoint` describe relations. `frozenset` has no mutating methods and can be used as a mapping key. [Python set types](https://docs.python.org/3.10/library/stdtypes.html#set-types-set-frozenset)

A C++ `unordered_set` offers typical constant-time membership and has no sorted key order. `set` and `multiset` support sorted traversal and logarithmic bound queries. An ordered set comparator defines equivalence. Calling `multiset::erase(key)` erases all equivalent keys in time proportional to the number erased plus logarithmic lookup. To erase a single occurrence, use `find` and erase the resulting iterator after checking it. `equal_range` locates all equivalents. Computing `multiset::count(key)` also visits the matching entries, so repeated large count queries may favor a map of frequencies. [C++ associative containers](https://eel.is/c++draft/associative.reqmts)

## Combine sorted sets and bags

C++ `set_union`, `set_intersection`, `set_difference` and `set_symmetric_difference` operate on ranges already sorted by the same comparison. They scan in linear time in the two lengths and treat duplicate inputs as multiplicities. For example, intersection emits the smaller of the two counts for each key. Feed them from ordered containers or from explicitly sorted sequences. For two Python multisets, use `Counter` to represent counts and its arithmetic for positive-count results. [C++ set operations](https://eel.is/c++draft/alg.set.operations), [Python Counter](https://docs.python.org/3.10/library/collections.html#collections.Counter)

<!-- example -->

## Exercise and answer

You need the smallest remaining value at least `x`, then must remove exactly one occurrence. In C++ use `multiset.lower_bound(x)`, check against `end`, read the value and erase that iterator. In Python a sorted unique-key list plus counts can work for mostly static keys. Frequent insertion or deletion in that list costs linear shifts, so consider a heap when `x` is a fixed minimum or a dedicated balanced tree when arbitrary bounds are essential.
