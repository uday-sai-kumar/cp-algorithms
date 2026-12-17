1. `n` is initialized to `1'000'000'000` as a `std::int64_t`. The multiplication uses that wide type and prints `1000000000000000000`.
2. In `positive_mod(-13, 5)`, truncating division gives quotient `-2` and remainder `-3`. The helper adds the positive modulus to the negative remainder, so the second line is `2`.
3. The mask `0b101101` holds set bits at positions `0`, `2`, `3`, and `5`. `std::popcount` returns `4`, which is printed on the third line.
4. `std::gcd(42, 56)` returns `14`. The numbers are `14 × 3` and `14 × 4`, and `3` and `4` are coprime. The last line is `14`.

<!-- python -->

1. `n` is the integer one billion. Python's integer multiplication yields the exact square, so the first line is `1000000000000000000`.
2. Python's remainder with a positive divisor follows floor division. Here the quotient of `-13 // 5` is `-3`, so the remainder is `-13 - (-3 * 5) = 2`. That is the second line.
3. `mask.bit_count()` counts the four ones in `0b101101`, producing the third line `4`.
4. `math.gcd(42, 56)` returns the common factor `14`, which is printed last.
