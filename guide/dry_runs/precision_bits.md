1. The shift starts with a `std::uint64_t` value of `1`. Moving its set bit to position `40` gives the first output line, `wide 1099511627776`.
2. The mask `0b10110` equals `22`. OR with `1U << 0` sets the lowest bit and produces `23`. AND with the complement of `1U << 2` clears bit `2` and produces `18`, so the next line is `masks 23 18`.
3. The two mask expressions leave `mask` itself equal to `0b10110`. It holds three set bits, so `std::popcount(mask)` supplies `set bits 3`.
4. The absolute difference between `0.1 + 0.2` and `0.3` is smaller than `1e-12`. The check sets `close` to true and the final conditional expression prints `near true`.

<!-- python -->

1. The integer shift `1 << 40` produces `1099511627776`, so the first line is `wide 1099511627776`.
2. The mask `0b10110` is `22`. OR with `1` sets bit `0` to get `23`. AND with `~(1 << 2)` clears bit `2` to get `18`, giving `masks 23 18`.
3. `mask.bit_count()` reads the unchanged mask, whose set bits are at positions `1`, `2`, and `4`. The line is `set bits 3`.
4. The float expression `0.1 + 0.2` is close enough to `0.3` for the absolute comparison with `1e-12`. The last `print` forms `near true`.
