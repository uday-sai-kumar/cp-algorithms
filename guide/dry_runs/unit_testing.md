1. Set up the four input and expected-result pairs `(-1, 0)`, `(0, 0)`, `(5, 5)`, and `(11, 10)`. The loop unpacks one pair at a time and calls `clamp_to(input, 0, 10)`.
2. For -1, the below-range branch returns 0. For 0 and 5, the original values already fit, so both are returned. For 11, the above-range branch returns 10.
3. Each returned result matches its paired expectation. If any differs, the test reports the failing input to standard error and exits with status 1.
4. Call `clamp_to(2, 3, 1)`. Since the lower bound 3 exceeds the upper bound 1, the function throws `std::invalid_argument` before checking the value. The matching catch counts that expected failure as the fifth successful check and prints `passed=5`.

<!-- python -->

1. Load the two methods of `ClampTests` into a suite and run them with a text runner that writes its report into `StringIO`.
2. In `test_examples`, run a subtest for each of -1, 0, 5, and 11. `max(value, 0)` produces 0, 0, 5, and 11. The enclosing `min(..., 10)` then produces 0, 0, 5, and 10, matching all four assertions.
3. In `test_reversed_interval`, pass value 2 with low 3 and high 1. The guard raises `ValueError` and `assertRaises` treats that exception as the expected outcome.
4. The suite result is successful, so the script prints `passed=5`, summarizing the four value checks and one exception check. If a check had failed, the captured report would go to standard error and the script would exit with status 1.
