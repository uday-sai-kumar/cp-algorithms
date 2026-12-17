1. `Stock original{8}` initializes `units_` to 8. The constructor accepts that count because it is nonnegative.
2. `Stock snapshot = original` copies the integer into a separate object. `Stock& shared = original` binds a reference to the original.
3. `shared.take(3)` subtracts 3 from the original, leaving 5. `snapshot.take(1)` subtracts 1 from the still-independent count of 8, leaving 7.
4. `original.take(6)` sees that 6 exceeds the 5 available. It returns `false` before subtracting, so the original still holds 5.
5. The two `units()` calls read the final counts. The program prints `original=5`, `snapshot=7`, and `large request=declined` on successive lines.

<!-- python -->

1. `Stock(8)` passes the nonnegative validation and stores 8 in `original._units`.
2. `copy(original)` creates a separate shallow snapshot. Its count is an immutable integer. `shared = original` adds a second name for the original object.
3. `shared.take(3)` replaces the original's `_units` with 5. `snapshot.take(1)` replaces the snapshot's `_units` with 7.
4. `original.take(6)` returns `False` because 6 exceeds 5. The original's count stays 5.
5. The `units` properties supply the two counts. The program prints `original=5`, `snapshot=7`, and `large request=declined` on successive lines.
