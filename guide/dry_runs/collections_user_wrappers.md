1. Call `scores.set("oak", 6)`. The nonnegative value passes validation and becomes the stored score.
2. Attempt to set `oak` to `-1`. Validation throws before changing the map, and the catch block sets `rejected = true`.
3. Copy the vector `[4, 8]` to `wrapped`, then push `9` onto the copy. The original has length two and the copy has length three.
4. Transform each letter of `oak` by its position in the lowercase alphabet into the corresponding uppercase letter, producing `OAK`.
5. Read the unchanged score and rejection flag for `score=6` and `rejected=yes`. Then print `original_count=2`, `wrapped_count=3` and `label=OAK`.

<!-- python -->

1. `Scores(oak=6)` initializes through the `UserDict` assignment path. The custom `__setitem__` accepts `6` and delegates to the base class.
2. Assigning score `-1` raises `ValueError` before the dictionary changes. The handler sets `rejected = True`.
3. `UserList([4, 8])` stores a fresh shallow copy. Appending `9` to that wrapper leaves the original two-element list alone.
4. `UserString("  oak  ").strip()` removes the surrounding spaces and `.upper()` converts the three letters to `OAK`.
5. Print the preserved score and flag as `score=6` and `rejected=yes`. The lists and string yield `original_count=2`, `wrapped_count=3` and `label=OAK`.
