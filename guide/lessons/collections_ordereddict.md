## Preserve order and change it explicitly

A Python `dict` preserves insertion order. `OrderedDict` also preserves it and adds efficient endpoint operations and explicit reordering. Assigning to an existing key keeps its position. Deleting it then inserting again places it last. `move_to_end(key, last=True)` moves an existing item to the last position, or to the first with `last=False`. A missing key raises `KeyError`. `popitem(last=True)` removes and returns the last pair, or the first with `last=False`, and raises `KeyError` when empty. [Python OrderedDict](https://docs.python.org/3.10/library/collections.html#collections.OrderedDict)

`reversed` visits keys from last to first, and the keys, items and values views support reverse iteration. Equality between `OrderedDict` instances is sensitive to item order. Equality with another mapping compares contents independently of iteration order. Mapping union is available from Python 3.9. A duplicate key takes the right operand's value but an existing key keeps its position.

## Define the policy separately from storage

Use `move_to_end` in a least-recently-used policy when a cached item is accessed. With most recently used items at the right, `popitem(last=False)` evicts the least recent entry. Access by key and endpoint movement have typical constant-time cost in CPython. A plain `dict` can mimic moving to the right with `d[key] = d.pop(key)`, but cannot move to the left efficiently using an equivalent built-in operation. Use `functools.lru_cache` when the cache directly memoizes a suitable function. [Python functools](https://docs.python.org/3.10/library/functools.html#functools.lru_cache)

A comparable C++ design combines `std::list` for current order and an `unordered_map<Key, list::iterator>` for direct lookup. `list::splice` moves one list node without invalidating its iterator. Remove the corresponding index entry when removing a node, and update both structures when inserting. This keeps typical lookup and repositioning constant-time. A C++ `std::map` orders by key, so it solves a different lookup problem. [C++ list operations](https://eel.is/c++draft/list.ops)

<!-- example -->

## Exercise and answer

Start with `a, b, c` and move `b` to the end. Which key does `popitem(last=False)` remove? The order becomes `a, c, b`, so it removes `a`. The equivalent cost model in C++ uses a list splice followed by erasing its front node and its hash index entry.
