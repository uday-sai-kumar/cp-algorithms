## Lookup and ordering

Python `dict` and C++ `std::unordered_map` hash keys. With effective hash distribution they typically take constant time to look up a key, with linear worst-case lookup. C++ `std::map` uses a strict weak ordering and provides logarithmic lookup, insertion and erasure by key. Its `lower_bound` and `upper_bound` locate key intervals in logarithmic time, plus the cost of reading the matching entries. Python's standard library has no ordered tree map. Sorting the dictionary keys can be simpler when queries are infrequent. [Python mapping types](https://docs.python.org/3.10/library/stdtypes.html#mapping-types-dict), [C++ associative container requirements](https://eel.is/c++draft/associative.reqmts), [C++ unordered container requirements](https://eel.is/c++draft/unord.req)

The mapping invariant is that keys equivalent under equality have the same hash. A mutable value that can change a key's hash or comparison order makes a poor key. Python lists and dictionaries are unhashable. A tuple of hashable values often makes a good composite key. In C++ provide a hasher for a composite key when no standard specialization is available. For a tree's comparator, equivalent keys satisfy `!comp(a,b) && !comp(b,a)`.

## Mutation and absence

Python `mapping[key]` raises `KeyError` for an absent key in a plain dictionary. `mapping.get(key, fallback)` reads without inserting, while `mapping.setdefault(key, initial)` inserts only for a missing key. The default argument expression is evaluated before the call. `keys()`, `values()` and `items()` are live views. Adding or removing keys during iteration can raise an error or skip entries. For a safe key-removal pass, iterate over `list(mapping)`.

In C++, `operator[]` inserts a value-initialized mapped value when the key is absent. Use `find`, `contains` or `at` for a lookup without insertion. `try_emplace` avoids constructing a mapped object from its arguments when the key already exists. `insert_or_assign` has an explicit replacement policy. `unordered_map::reserve` can reduce rehashing. Rehash invalidates iterators, while references and pointers to existing elements survive. Map insertions preserve iterators and references, and map erasure invalidates those to erased elements. [C++ map modifiers](https://eel.is/c++draft/map.modifiers), [C++ unordered-map modifiers](https://eel.is/c++draft/unord.map.modifiers)

<!-- example -->

## Exercise and answer

Count values by category and output every category in alphabetical order. Choose a Python dictionary or a C++ hash map for counting, then sort the distinct keys once. For frequent range queries on changing keys in C++, keep a `std::map` instead. Distinguish a missing key from a stored value of zero by testing membership.
