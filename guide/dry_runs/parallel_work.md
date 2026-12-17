1. Start `sum_squares(1, 5)` with `std::async(std::launch::async, ...)`. The future represents the result of an independently scheduled call.
2. The worker's half-open interval contains 1, 2, 3, and 4. Its running sums are 1, 5, 14, and 30.
3. The main thread computes `sum_squares(5, 9)`. Its running sums are 25, 61, 110, and 174. Relative scheduling may change when each finishes.
4. `worker.get()` waits if necessary and retrieves 30. Since each task kept its own sum, the final combination simply adds 30 and 174 to print `sum of squares=204`.

<!-- python -->

1. Enter a `ThreadPoolExecutor` with one worker and submit `sum_squares(1, 5)`. `submit` returns a future for that call.
2. The worker's generator produces the squares `1, 4, 9, 16` for `range(1, 5)`. Its local `sum` returns 30.
3. The main thread evaluates `sum_squares(5, 9)`. Its generator produces `25, 36, 49, 64`, whose sum is 174. The subtotals are independent of scheduling.
4. `worker.result()` waits for and retrieves 30. The f-string adds it to 174 and prints `sum of squares=204`. Leaving the context shuts down the executor.
