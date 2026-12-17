1. `main()` disables synchronization with C streams and unties `cin` from `cout`. The first extraction reads `cases = 2`.
2. The first case reads `count = 3` and initializes `total = 0`. Extracting `7`, `-3`, and `5` updates `total` to `7`, `4`, and `9`.
3. The first pass through the case loop prints `9` and a newline.
4. The second case reads `count = 4` and initializes a fresh `total = 0`. The four extracted values `1`, `2`, `3`, and `4` give totals `1`, `3`, `6`, and `10`.
5. The second pass prints `10`. The case counter then reaches `2` and the outer loop ends.

<!-- python -->

1. `read().split()` supplies byte tokens in the order `2, 3, 7, -3, 5, 4, 1, 2, 3, 4`. The mapped iterator converts tokens to integers as `next` requests them.
2. The first `next` obtains the case count `2`. For the first case, the next token gives `count = 3`, and the sum consumes `7`, `-3`, and `5` to produce `9`.
3. Appending the first total as a string leaves `output = ["9"]`.
4. In the second case, `count = 4`. The generator supplies `1`, `2`, `3`, and `4` to `sum`, so the second total is `10` and `output` becomes `["9", "10"]`.
5. Joining with newlines and adding a final newline creates `"9\n10\n"`. `sys.stdout.write` emits both lines in one call.
