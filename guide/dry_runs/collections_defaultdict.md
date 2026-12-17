1. Create an empty hash map of vectors. `contains("north")` is false without creating a bucket, so print `before=absent`.
2. The first `east` subscript creates an empty vector before appending `5`. The first `west` subscript does the same before appending `3`.
3. Append `7` to the existing `east` vector. Its contents are `[5, 7]` and `west` holds `[3]`.
4. Read both existing vectors with `at` to print `east=5,7` and `west=3`.
5. Now subscript `north`, which value-initializes an empty vector. Print `created=0` for its length and `keys=3` for the map size.

<!-- python -->

1. Create `defaultdict(list)`. `get('north')` returns `None` without calling `list`, so the empty mapping prints `before=absent`.
2. The missing `east` and `west` subscripts each call `list()` and insert separate empty buckets. Append `5` and `3` respectively.
3. Append `7` to the existing `east` bucket. The two lists are `[5, 7]` and `[3]`.
4. Join the east values and read the first west value to print `east=5,7` and `west=3`.
5. Subscript `north` to create a new empty list. Its length prints `created=0` and the dictionary now prints `keys=3`.
