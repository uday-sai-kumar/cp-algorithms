1. Begin with `[1, 2, 3]`. Push `4` to the back, then discard `1` from the front to maintain three elements and print `bounded=2,3,4`.
2. Push `7` to the front and remove `4` from the back, giving `[7, 2, 3]`. Push `8` and remove `3` the same way, yielding `left_batch=8,7,2`.
3. Rotate around the second element. The front value `8` moves to the back, giving `rotated=7,2,8`.
4. Inspect the front to print `pop_left=7`, then remove it and print `remaining=2,8`.

<!-- python -->

1. Begin with `deque([1, 2, 3], maxlen=3)`. Appending `4` automatically discards `1` from the opposite end and prints `bounded=2,3,4`.
2. `extendleft([7, 8])` first prepends `7` and discards `4`, then prepends `8` and discards `3`. The final order prints `left_batch=8,7,2`.
3. `rotate(-1)` moves leftmost `8` to the right end and prints `rotated=7,2,8`.
4. `popleft()` removes and returns `7` for `pop_left=7`. The subsequent print uses the remaining two values for `remaining=2,8`.
