1. With `a = -7` and `b = 3`, C++ integer division truncates toward zero. `quotient` becomes `-2` and `remainder` becomes `-1`, which supply `trunc -2 -1`.
2. The nonzero remainder and the divisor have opposite signs, so `adjust` is true. Subtracting one from the quotient and adding `3` to the remainder gives `-3` and `2`, which supply `floor -3 2`.
3. `denominator != 0` is false. The built-in `&&` short-circuits before division, so `safe_check` is false.
4. In `2 + 3 * 4`, the product is `12` and the sum is `14`. The third output line is `precedence 14`.
5. The conditional expression selects the literal `"false"` for `safe_check`, so the final line is `guard false`.

<!-- python -->

1. With `a = -7` and `b = 3`, dividing the absolute values with `//` gives a magnitude of `2`. The differing signs make `quotient` equal to `-2`, and `a - b * quotient` gives the remainder `-1`.
2. `divmod(-7, 3)` uses floor division and returns `(-3, 2)`. The first two output lines show both results in order, `trunc -2 -1` and `floor -3 2`.
3. The comparison `denominator != 0` is false. The `and` expression short-circuits before evaluating `12 // denominator`, so `safe_check` is false.
4. Multiplication precedes addition in `2 + 3 * 4`. The third line is `precedence 14`.
5. The final conditional expression turns the false result into the lowercase text `"false"`, producing `guard false`.
