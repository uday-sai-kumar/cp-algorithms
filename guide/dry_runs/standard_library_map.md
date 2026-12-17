1. Declare `mask` as an unsigned integer. The binary literal `0b10110` denotes decimal 22.
2. Inspect its bit weights. The 16, 4, and 2 positions are set, so `std::popcount(mask)` returns 3 and the first output line is `set bits=3`.
3. Give `std::lcm` the positive integers 12 and 18. Their greatest common divisor is 6, so the least positive common multiple is `(12 / 6) * 18 = 36`.
4. Insert that result after the second label to print `lcm=36`. The count and LCM come from the `<bit>` and `<numeric>` standard-library headers.

<!-- python -->

1. Bind `mask` to the integer written as `0b10110`, which represents 22.
2. Call the integer method `mask.bit_count()`. It counts three set bits, at the 16, 4, and 2 positions. The first f-string becomes `set bits=3`.
3. Call the imported standard-library function `math.lcm` through its local name `lcm(12, 18)`. The common multiple is 36 since the common factor of 6 is counted only once.
4. The second f-string inserts 36 and prints `lcm=36`.
