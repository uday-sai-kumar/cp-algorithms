1. Load `values = {10, 2, -1, 4, -2}` and create a six-entry prefix array. Value initialization makes `prefix[0] = 0`, the sum before the first element.
2. At each index `i`, set `prefix[i + 1] = prefix[i] + values[i]`. The sequence of computed entries is `10, 12, 11, 15, 13`, so the full array is `[0, 10, 12, 11, 15, 13]`.
3. The query uses `left = 1` and `right = 4`. With half-open endpoints `[1, 4)`, the desired elements are 2, -1, and 4.
4. `prefix[4] = 15` includes the first four elements. Subtracting `prefix[1] = 10` removes the single element before the query and prints `5`.

<!-- python -->

1. Use the same list `[10, 2, -1, 4, -2]`. `accumulate(values, initial=0)` yields the initial zero before consuming any items.
2. The successive running additions yield `10, 12, 11, 15, 13`. `list(...)` stores all six results, so `prefix[i]` can be accessed directly for any boundary.
3. Assign `left = 1` and `right = 4`. `prefix[right]` is 15 and `prefix[left]` is 10. Their difference isolates indices 1, 2, and 3.
4. `print(prefix[right] - prefix[left])` outputs `5`. The query uses two indexed lookups after the initial pass through the input.
