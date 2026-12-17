## Choose the access discipline

LIFO gives a stack, FIFO gives a queue and an extremum of priority gives a priority queue. A Python `list` is an efficient stack with end `append` and `pop`. Use a `deque` for a single-threaded FIFO. `queue.Queue`, `LifoQueue` and `PriorityQueue` provide synchronized operations when producers and consumers need coordination. A C++ `stack` exposes `top`, `push`, `emplace` and `pop`. A `queue` exposes `front`, `back`, `push`, `emplace` and `pop`. Access the value before C++ `pop`, which returns no element. [Python queue types](https://docs.python.org/3.10/library/queue.html), [C++ container adaptors](https://eel.is/c++draft/container.adaptors)

## Maintain a heap

A binary heap guarantees parent–child order. It exposes the extremum in constant time and has logarithmic insertion and removal. Building from an existing array with `heapq.heapify` or `std::make_heap` is linear. Heap storage order alone gives no sorted iterator. Python `heapq` builds a min heap on a list. Use `heap[0]` to inspect and `heappop` to remove. `heappushpop` returns the smaller of the new item and the old minimum, with heap size unchanged when the heap was nonempty. `heapreplace` pops the previous minimum then inserts the new item, and raises on an empty heap. `nsmallest` and `nlargest` extract a limited number of extrema. `heapq.merge` lazily merges already sorted inputs. [Python heapq](https://docs.python.org/3.10/library/heapq.html), [C++ heap operations](https://eel.is/c++draft/alg.heap.operations)

In C++, `priority_queue<T>` uses `less` by default, so `top` is the greatest element. Use `greater<T>` for a min heap with comparable entries. For ties, compare tuples such as `(priority, arrival_index, item)`. The serial resolves every tie before payload comparison, even when payloads lack a natural order. A comparator must implement strict weak ordering. If a queued priority changes, push a fresh entry and skip stale ones on pop, or use an indexed priority queue that supports updating keys.

<!-- example -->

## Exercise and answer

Keep the four largest scores while reading a stream. Maintain a min heap capped at four. If it is full and a new score is larger than the minimum, replace that minimum. Each input costs `O(log 4)` time in the worst case and only four scores remain stored. Negating numeric priorities is another way to reverse a fixed numeric order, provided the chosen numeric type can represent the negated values.
