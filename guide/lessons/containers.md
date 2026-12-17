## Pick the operations your algorithm needs

A **sequence** keeps positions. C++ `vector` and Python `list` support constant-time indexing and amortized constant-time appends. Moving many elements costs linear time, so repeatedly removing from the front of a vector or list is a poor fit for a FIFO queue. A **deque** supports adding and removing at both ends efficiently. C++ deques also support constant-time indexing. Python's `collections.deque` is optimized for its ends, and access in the middle is linear. [Python deque reference](https://docs.python.org/3.10/library/collections.html#deque-objects).

A **map** stores a value per key and a **set** records membership. C++ `unordered_map` and `unordered_set`, and Python `dict` and `set`, use hashing and typically provide average constant-time lookup. C++ ordered `map` and `set` maintain sorted keys with logarithmic operations. Python dict iteration preserves insertion order, which differs from sorted key order. For reproducible sorted output, sort the keys explicitly or choose an ordered representation appropriate to the language.

## Count and check membership without losing the intent

The sample counts each word and separately counts distinct words. `red` appears twice among three distinct words. For an integer-valued C++ map, `++counts[word]` initializes a previously unseen key to zero and then increments it. This is suitable when updating a count. In a read-only lookup, use `find`, `contains`, or a known-present `at` call to avoid inserting data. Python's `Counter` conveniently returns zero for missing keys on subscripting. A plain Python dict can use `counts.get(word, 0)` for a similar read. [Counter semantics](collections_counter.html).

## Queue order and priority order

A FIFO queue removes the oldest waiting item. Push right and pop left for that order. In the sample, pushing 3 to the **front** deliberately gives it immediate service, so the remaining entries are 6 and 9. The subsequent **heap** exposes the minimum remaining item, 6. The C++ priority queue defaults to maximum-first and uses `std::greater<>` here for minimum-first. Python's `heapq` is minimum-first. Read the minimum in constant time and push or pop in logarithmic time. A heap tracks a partial order. To retrieve items in sorted order, pop successively or sort them once when all values are already available. [Queues and heaps](library_queues_heaps.html).

<!-- example -->

## Exercises and solutions

1. Build a FIFO queue for a breadth-first search. Which deque end receives newly discovered vertices?
   **Solution.** Append on the right and remove from the left. Each new vertex waits behind the vertices discovered earlier.
2. A query asks whether an integer was seen before, but it never needs the visit count. What structure is enough?
   **Solution.** A set stores membership without a count. If queries specifically need ascending traversal, use an ordered set or sort the collected keys.
