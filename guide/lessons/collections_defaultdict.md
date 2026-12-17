## Understand the factory hook

`defaultdict(factory, mapping_or_pairs)` initializes like a `dict` plus a callable `default_factory`. When a missing key is accessed with `d[key]`, `__missing__` calls the current factory with no arguments, stores the returned value and returns it. If the factory is `None`, the subscript raises `KeyError`. A factory exception propagates and prevents insertion. `default_factory` is writable and changing it only affects later missing subscripts. [Python defaultdict](https://docs.python.org/3.10/library/collections.html#collections.defaultdict)

Membership, `get`, iteration and `setdefault` follow normal mapping behavior. In particular, `get` can probe without creating a bucket, and `setdefault` inserts the fallback supplied by its call. `copy()` preserves the factory and shares existing mapped objects, like a shallow dictionary copy. `|` and `|=` are available from Python 3.9. The result of merging mappings is based on key overwriting, which differs from combining each key's bucket contents.

## Choose the factory and the lookup

Use `list` for ordered groups, `set` for deduplication and `int` to begin counts at zero. A callable that returns the same mutable object every time would make different keys share one bucket. Pass a factory that constructs each result independently. Grouping `n` records normally costs `O(n)` time and space under the usual hash-table assumptions. For read-only lookups use `get` or membership to preserve the number of distinct stored groups.

A C++ `unordered_map<Key, std::vector<Value>>` groups records with `map[key].push_back(value)`. The subscript value-initializes a missing vector. `find` and `contains` avoid insertion. A custom per-key initialization can use `try_emplace`, followed by using the iterator it returns. For sorting and range scans choose `std::map` and accept logarithmic key lookups. [C++ unordered map access](https://eel.is/c++draft/unord.map.elem)

<!-- example -->

## Exercise and answer

A routine that probes `buckets[unknown]` is called for every missing ID. Why does the mapping grow? The subscript inserts the factory's result. Use `buckets.get(unknown)` for a lookup without mutation. If `None` is also legitimate stored data, use a distinct sentinel or test membership.
