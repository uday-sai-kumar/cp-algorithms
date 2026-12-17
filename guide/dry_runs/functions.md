1. `original` starts as the vector `[2, 5]`. The call to `append_copy(original)` passes the vector by value and supplies the default integer `7`.
2. Inside `append_copy`, pushing `7` changes the parameter's vector to `[2, 5, 7]`. The returned vector is saved as `copied`.
3. `append_in_place(original, 11)` receives an lvalue reference. Its push updates the caller's vector to `[2, 5, 11]`.
4. `std::ranges::minmax(copied)` returns the two extrema, `2` and `7`. The structured binding names them `low` and `high`.
5. The last elements of `original` and `copied` are `11` and `7`. The three output lines are `original last 11`, `copy last 7`, and `copy bounds 2 7`.

<!-- python -->

1. `original` refers to `[2, 5]`. Calling `append_copy(original)` binds `values` to that list and uses the default value `7`.
2. The call to `values.copy()` creates a separate list. The function appends `7` to it and returns `[2, 5, 7]`.
3. In `append_in_place(original, 11)`, `values.append(11)` mutates the list shared with the caller, making `original` equal to `[2, 5, 11]`.
4. Applying `min` and `max` to the copy produces the tuple `(2, 7)`. Unpacking binds `low = 2` and `high = 7`.
5. Index `-1` reads the final elements of the respective lists. The three lines are `original last 11`, `copy last 7`, and `copy bounds 2 7`.
