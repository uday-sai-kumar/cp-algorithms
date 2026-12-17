1. `std::array{5, 8, 13}` deduces `std::array<int, 3>`. The constructor parameter lets class template deduction infer `Batch<int, 3>` for `readings`.
2. The string array similarly gives `names` the type `Batch<std::string, 2>`. Each constructor moves its array parameter into its own `values_` member.
3. `readings.size()` returns its capacity of 3. `readings.at(1)` checks the index and returns a const reference to 8.
4. `names.size()` returns 2 and `names.at(1)` returns a const reference to `Hana`. The two output lines are `3 8` and `2 Hana`.

<!-- python -->

1. `Batch[int]([5, 8, 13])` calls the initializer and stores `(5, 8, 13)`. The explicit type argument describes its items to a type checker.
2. `Batch[str](["Mina", "Hana"])` uses the same initializer and stores `("Mina", "Hana")` in a separate instance.
3. `len(readings)` calls `__len__` and returns 3. `readings.at(1)` checks that 1 is in bounds and returns the second item, 8.
4. The string batch has length 2 and its second item is `Hana`. The program prints `3 8` followed by `2 Hana`.
