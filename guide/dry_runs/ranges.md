1. The source array holds `[3, 1, 4, 1, 5]`. The filter view selects odd values and the transform view squares each selected value as traversal requests it.
2. The first two selected entries are `3` and `1`. Their squares print as `9` and `1` on separate lines.
3. The filter skips the even entry `4`. The remaining odd entries `1` and `5` produce the next two lines, `1` and `25`.
4. The prefix array starts with a zero for the empty prefix. Starting at its second position, `std::partial_sum` inserts `3`, `4`, `8`, `9`, and `14`, using the entire original array.
5. The half-open query `[1, 4)` uses `prefix[4] - prefix[1] = 9 - 3`. The last line is `6`.

<!-- python -->

1. The generator reads `[3, 1, 4, 1, 5]`, yields a square only when the odd-value test succeeds, and supplies values when the loop requests them.
2. Iteration squares `3` and `1` to print `9` and `1`. It skips `4`, then squares the remaining `1` and `5` to print `1` and `25`.
3. `accumulate(values, initial=0)` starts with the empty-prefix total `0` and adds each original value in order. Materializing it gives `[0, 3, 4, 8, 9, 14]`.
4. The query subtracts `prefix[1]` from `prefix[4]`, leaving the sum of entries at indices `1`, `2`, and `3`. The calculation `9 - 3` supplies the final line `6`.
