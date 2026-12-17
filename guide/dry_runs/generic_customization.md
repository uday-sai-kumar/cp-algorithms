1. `count_calls` deduces the multiplier lambda's closure type for `Function` and receives the lambda by value.
2. The returned mutable lambda stores the moved callable and its own `calls = 0`. `main` binds it to `scale`.
3. Calling `scale(3, 4)` increments the counter to 1 and prints `call 1`. `std::invoke` forwards the arguments to the multiplier, which returns `12` into `first`.
4. Calling `scale(2, 5)` uses the same closure, so it prints `call 2`. The multiplier returns `10` into `second`.
5. After both calls finish, `main` prints `results 12 10`.

<!-- python -->

1. Defining `scale` passes the original function to `count_calls`. This call initializes the enclosed `calls` counter to zero.
2. `@wraps(function)` copies metadata to the wrapper. `count_calls` returns that wrapper and Python binds it to `scale`. Its `ParamSpec` annotations describe the forwarded arguments for static checking.
3. `scale(3, 4)` increments the nonlocal counter to 1, prints `call 1`, then invokes the original with both positional arguments. The return value is 12.
4. `scale(2, factor=5)` increments the same counter to 2 and prints `call 2`. The wrapper forwards `2` as a positional argument and `factor=5` as a keyword, returning 10.
5. `main` prints both saved return values as `results 12 10`.
