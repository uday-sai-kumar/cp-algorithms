1. Read the array `['a', 'a', 'b', 'a', 'a']` by runs of equal neighbors. `chunk_by` and the fallback index scan both split it into `aa`, `b`, `aa`.
2. Emit each run length, in encounter order, to print `runs=2,1,2`. The two `a` runs remain separate because `b` lies between them.
3. `partial_sum` writes the sums `2`, `2 + 3 = 5` and `5 + 4 = 9` into `prefix`, giving `prefix=2,5,9`.
4. The nested loops use `j > i` on `"abc"`. With `i = 0` they emit `ab` and `ac`, then `i = 1` emits `bc`, giving `pairs=ab,ac,bc`.

<!-- python -->

1. `groupby("aabaa")` creates the adjacent groups `aa`, `b`, `aa` in that order.
2. The comprehension consumes each inner group before asking for the next one. Counting their items yields `[2, 1, 2]`, which prints `runs=2,1,2`.
3. `accumulate([2, 3, 4])` yields `2`, `5` and `9`. Convert each to text during joining and print `prefix=2,5,9`.
4. `combinations("abc", 2)` yields index pairs `(0, 1)`, `(0, 2)` and `(1, 2)`. Join the characters in each pair and then join the three words to print `pairs=ab,ac,bc`.
