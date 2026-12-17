1. `int rounds{}` initializes `rounds` to `0`. `missing` is an empty optional, while `zero` and `earned` hold `0` and `7`.
2. Streaming `rounds` writes `rounds 0`.
3. In `choose_score(missing, 12)`, the copied optional is empty. `value_or(12)` supplies the fallback, giving `missing 12`.
4. In `choose_score(zero, 12)`, the optional contains `0`, so `value_or(12)` returns the stored integer and prints `zero 0`.
5. `choose_score(earned, 12)` returns the stored `7`, producing `earned 7`.

<!-- python -->

1. `rounds` starts at `0`. The three score bindings are `missing = None`, `zero = 0`, and `earned = 7`.
2. The first `print` writes `rounds 0`.
3. With `missing` passed into `choose_score`, the test `score is None` succeeds. The expression returns `12`, producing `missing 12`.
4. With the integer `0` passed in, the identity check is false and the expression keeps the score. The line is `zero 0`.
5. Passing `7` also selects the score, so the final line is `earned 7`.
