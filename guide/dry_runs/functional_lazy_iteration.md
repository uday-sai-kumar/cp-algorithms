1. Create the lazy range for integers `1` through `9`. The filter keeps `2`, `4`, `6`, `8`, and the transform squares them when needed.
2. `take(3)` exposes only the first three results, `4`, `16`, `36`.
3. Dereference the view's first iterator to print `first=4`. This leaves the view available from its beginning for another traversal.
4. Apply `drop(1)` to the original three-result view. The new view starts at `16` and has elements `16`, `36`.
5. Materialize these two values with `ranges::to` or the fallback append loop. Index the resulting vector to print `rest=16,36`.

<!-- python -->

1. Create the `even_squares(10)` generator and wrap it in `islice` with a limit of three yields. Neither call consumes a square yet.
2. `next(squares)` starts the generator. It skips odd `1`, yields `2 * 2 = 4`, and prints `first=4`.
3. `list(squares)` advances the same iterator, skipping `3` and `5` and collecting `4 * 4 = 16` and `6 * 6 = 36` as its second and third yields.
4. The slice has now used all three allowed yields. Convert the two stored values to strings and print `rest=16,36`.
