1. Read the scores and names in input order `7:oak`, `3:pear`, `7:ash`, `9:plum`.
2. Stable-sort by the `score` member to obtain `3:pear`, `7:oak`, `7:ash`, `9:plum`. The original order of the two score-`7` entries is preserved.
3. Traverse the sorted records to print `order=pear,oak,ash,plum`.
4. `equal_range` for score `7` spans the two matching records at indices `1` and `2`. The endpoint offsets give `lower_7=1` and `upper_7=3`.
5. Search for score `8`. It belongs between the final `7` and the `9`, with no equal item, so print `found_8=no`.

<!-- python -->

1. Set the key extractor to tuple element `0`, the score. Pass it to `sorted` for the four `(score, name)` pairs.
2. The sorted keys are `[3, 7, 7, 9]` and stability keeps `oak` before `ash`. Join the names and print `order=pear,oak,ash,plum`.
3. `bisect_left` returns the first position with score at least `7`, giving `lower_7=1`. `bisect_right` passes both equal scores and gives `upper_7=3`.
4. For target `8`, `bisect_left` returns index `3`. That index exists but contains score `9`, so the equality test fails and prints `found_8=no`.
