1. Start the hash map with `beta: 2` and `alpha: 5`. `try_emplace("alpha", 99)` encounters the existing key and retains its value `5`.
2. `insert_or_assign("gamma", 7)` adds the third key. The `find("delta")` lookup returns `end()` and leaves the map with three entries.
3. Read `alpha` with `at` and convert the failed lookup to its fallback to print `found=5` and `missing=-1`.
4. Read the hash map's size and print `size=3`.
5. Copy its entries into a `std::map`. Walking that map in key order and joining with commas prints `keys=alpha,beta,gamma`.

<!-- python -->

1. Start `counts` with `beta: 2` and `alpha: 5`. `setdefault("alpha", 99)` returns the stored `5`.
2. Assign `7` to `counts["gamma"]`. The insertion-order keys are now `beta`, `alpha`, `gamma`.
3. The `alpha` subscript and `get('delta', -1)` produce `found=5` and `missing=-1`. The fallback probe leaves the dictionary with three keys.
4. Print `size=3` from `len(counts)`.
5. Sort the keys lexicographically and join them to print `keys=alpha,beta,gamma`.
