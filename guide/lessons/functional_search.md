## Sort by a key and preserve ties

Python `sorted(data, key=..., reverse=...)` returns a new list. `list.sort` changes the list in place and returns `None`. Both are stable, including with `reverse=True`. A key function runs once per item for the sort. Use a tuple key to compare multiple fields and combine stable passes when tie-break fields need different directions. In C++, `std::ranges::sort` supports a projection and comparator, but ties have no promised stability. Choose `std::ranges::stable_sort` when equal projected values must keep input order. A C++ comparator must implement strict weak ordering. A relation such as `a <= b` violates irreflexivity. [Python Sorting HOWTO](https://docs.python.org/3.10/howto/sorting.html), [C++ ordering algorithms](https://eel.is/c++draft/alg.sorting)

## Find a bound or an equal interval

Python `bisect_left` locates the first position whose key is at least the desired key under ascending order, and `bisect_right` returns the first position whose key is greater. These delimit the half-open interval of equal values. `bisect(..., key=...)` calls the key on stored items, independently of the search key. With `insort` the item is stored unchanged and its key participates in the search. `insort` still takes linear time for list insertion because entries shift. Cache or precompute expensive comparison keys for repeated searches. [Python bisect](https://docs.python.org/3.10/library/bisect.html)

C++ `ranges::lower_bound`, `upper_bound`, `equal_range` and `binary_search` take a comparator and projection. They perform logarithmically many comparisons on a suitably ordered or partitioned range. With forward iterators, traversal can still cost linear time. On `set` or `map`, call the container's bound member for logarithmic tree traversal. After `lower_bound`, check that the position is within the range and equivalent to the searched key before claiming membership. [C++ binary search algorithms](https://eel.is/c++draft/alg.binary.search)

## Select only as much order as needed

`nth_element` usually takes linear time and partitions around the element of a specified rank, leaving each side unsorted. `partial_sort` orders the first `k` items in roughly `O(n log k)` time for `k` larger than one. In Python, small top-k jobs often fit `heapq.nsmallest` or `nlargest`. When nearly all items are needed, sorting can be simpler. For streaming input maintain a bounded heap. [C++ nth_element](https://eel.is/c++draft/alg.nth.element), [Python heapq](https://docs.python.org/3.10/library/heapq.html)

<!-- example -->

## Exercise and answer

The sorted scores are `3, 7, 7, 9`. What are the lower and upper positions for `7`, and what is the lower position for missing `8`? They are `1`, `3` and `3`. Index `3` points to `9`, so `8` is absent despite its insertion point being in range.
