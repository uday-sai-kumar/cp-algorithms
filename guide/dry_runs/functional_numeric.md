1. Sort `[8, 2, 6, 4]` into `[2, 4, 6, 8]`. The floating-point sum is `20.0`, so dividing by four gives `5.0`. The midpoint of central values `4` and `6` is also `5.0`.
2. Seed the `mt19937` engine with `42`. `sample` selects three of the four values without replacement. A separate draw uses the same engine with an inclusive `1` to `6` distribution.
3. For inputs `12` and `18`, the greatest common divisor is `6` and the least common multiple is `36`. Print `gcd=6` and `lcm=36`.
4. Fixed formatting with one fractional digit prints `mean=5.0` and `median=5.0`.
5. The sample holds three values and the die draw falls in the requested interval. Report those properties as `sample_size=3` and `in_range=yes`.

<!-- python -->

1. Keep `values = [8, 2, 6, 4]` and seed `Random(42)`. `sample(values, 3)` chooses three distinct positions, then `randint(1, 6)` draws from both endpoints inclusively.
2. `gcd(12, 18)` returns `6` and `lcm(12, 18)` returns `36`. Print `gcd=6` and `lcm=36`.
3. `fmean` divides the sum `20` by four and formats the result as `mean=5.0`.
4. `median` uses the two central values `4` and `6` of the sorted order, averaging them to print `median=5.0`. The original list stays in its given order.
5. Print the sample length and test `1 <= draw <= 6`, giving `sample_size=3` and `in_range=yes`.
