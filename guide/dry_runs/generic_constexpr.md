1. `squares<6>()` instantiates with `N = 6`, which passes the size assertion. The `constexpr` variable requires the array to be initialized during constant evaluation.
2. The loop assigns the square of each index from 0 through 5. The resulting `std::array<std::uint32_t, 6>` holds `[0, 1, 4, 9, 16, 25]`.
3. The immediate call `one_based(3)` gives `position = 4` at compile time. The next `static_assert` verifies that `table[4]` is 16.
4. `query` is an ordinary variable initialized to 5. `table.at(query)` checks the index and selects 25. The two lines are `table[4]=16` and `table[5]=25`.

<!-- python -->

1. When the module executes, `TABLE: Final = squares(6)` calls `squares`. `Final` describes the binding to a type checker.
2. `range(6)` supplies indices 0 through 5. The tuple consumes their squares in order, giving `TABLE = (0, 1, 4, 9, 16, 25)`.
3. In `main`, the expression `3 + 1` sets `position` to 4 and the assertion checks that `TABLE[4]` equals 16.
4. Setting `query = 5` selects `TABLE[5] = 25`. The program prints `table[4]=16` and `table[5]=25` in order.
