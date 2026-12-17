1. Iterate through the ordered sets `{1, 2, 4}` and `{2, 4, 6}` with `set_intersection`. The matching values `2` and `4` fill `shared` in increasing order.
2. Build a multiset from `[2, 2, 4]`. Emit the shared values and count both copies of `2` to print `shared=2,4` and `two_count=2`.
3. Find one iterator to key `2` and erase that iterator. The multiset now contains `[2, 4]`, so print `after_remove=1`.
4. Search for the first element at least `3` with `lower_bound(3)`. That iterator points to `4`, yielding `smallest_at_least_3=4`.

<!-- python -->

1. Intersect the two sets and sort the result to obtain `shared = [2, 4]`.
2. `Counter([2, 2, 4])` records counts `{2: 2, 4: 1}`. Print `shared=2,4` followed by `two_count=2`.
3. Decrement the count of `2` to `1` and print `after_remove=1`.
4. Of the keys `2` and `4`, only `4` is at least `3` and has a positive count. The minimum of the qualifying keys prints `smallest_at_least_3=4`.
