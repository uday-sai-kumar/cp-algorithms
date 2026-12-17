1. `grid` starts with rows `[1, 2]` and `[3, 4]`. The reference `first_row` denotes the row already stored at index `0`.
2. Copying the outer vector into `independent` copies both inner vectors and their integer values. The first row in each grid is still `[1, 2]` at that point.
3. Writing `9` at index `1` through the reference changes the original first row to `[1, 9]`. The copy retains `[1, 2]`, and the original second row remains `[3, 4]`.
4. The three stream expressions read those rows in order and write `original row 1 9`, `copy row 1 2`, and `other row 3 4`.

<!-- python -->

1. `grid` starts as `[[1, 2], [3, 4]]`. The assignment `first_row = grid[0]` gives another name to the first row list.
2. The comprehension makes a new outer list named `independent` and calls `copy()` for each row. Its rows contain the same integers in separate row lists.
3. Changing `first_row[1]` to `9` changes `grid[0]` to `[1, 9]`. The copied first row keeps `[1, 2]`, and the second original row keeps `[3, 4]`.
4. The `*` in each `print` passes the two row entries as separate arguments. The lines are `original row 1 9`, `copy row 1 2`, and `other row 3 4`.
