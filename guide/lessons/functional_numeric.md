## Keep integer and floating-point tasks distinct

Python `math.gcd`, `lcm`, `isqrt`, `factorial`, `comb` and `perm` return exact integers for integer inputs within their documented domains. Use `pow(base, exponent, modulus)` for modular exponentiation without building the full power. Python also uses a negative exponent to request a modular inverse and optional subsequent powering, when the inverse exists. `math.isqrt(n)` gives the floor of the exact square root of a nonnegative integer. Using `int(math.sqrt(n))` can round incorrectly for large integers. [Python math](https://docs.python.org/3.10/library/math.html), [Python pow](https://docs.python.org/3.10/library/functions.html#pow)

C++ `<numeric>` offers `gcd`, `lcm` and `midpoint`. Check fixed-width representability before arithmetic, including the result and magnitudes required by `gcd` and `lcm`. Choose a genuinely wide accumulator for a large sum. For floating-point questions, consider `math.fsum` for accurate summation, `hypot` for Euclidean length, `isfinite` for validation and `isclose` with tolerances chosen from the problem's scale. A fixed equality tolerance near zero may need an absolute component. [C++ numeric library](https://eel.is/c++draft/numerics)

## Describe data with the intended statistic

`statistics.mean` computes an arithmetic mean, while `fmean` produces a float. `median` is the middle value or average of the two middle values. `median_low` and `median_high` pick observed values. `mode` returns the first most frequent value, and `multimode` returns all ties in encounter order. `variance` and `stdev` use the sample denominator `n-1`. `pvariance` and `pstdev` use the population denominator `n`. `quantiles` provides cut points using an explicitly chosen method when necessary. Handle empty or undersized inputs intentionally. For large streams, a running sum and count compute the mean in constant space, whereas an exact median generally requires stored data or an order-statistic structure. [Python statistics](https://docs.python.org/3.10/library/statistics.html)

## Sample and reproduce experiments

Use `random.Random(seed)` for independent repeatable Python test data. `randrange` samples a range, `randint` includes both endpoints, `choice` picks one item, `choices` samples with replacement and optional weights, and `sample` chooses positions without replacement. `shuffle` updates a mutable sequence. In C++, pair an engine such as `std::mt19937` with a distribution such as `std::uniform_int_distribution`. Use `std::shuffle` to reorder and `std::sample` to select without replacement. Equal seeds do not ensure identical draws across languages or distribution implementations. For cross-language golden outputs, test properties or provide a shared fixed fixture. These seeded generators are for simulation. Use an appropriate secure randomness API for secrets. [Python random](https://docs.python.org/3.10/library/random.html), [C++ random numbers](https://eel.is/c++draft/rand)

<!-- example -->

## Exercise and answer

You observed `2, 4, 6, 8` from a larger population. What is their exact mean and which variance denominator estimates population variance from the sample? The mean is `5` and the sample variance uses `4 - 1 = 3`. Use denominator `4` when those four values constitute the entire population.
