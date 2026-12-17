1. Start from `[1, 2, 3, 5]` and build a view that retains even values or the specific value `5`. Its retained elements are `2` and `5`.
2. The transform calls the captured shift `x + 3` as the loop traverses the view, so the collected vector is `[5, 8]`. Print `mapped=5,8`.
3. Accumulate from seed `0` to get `0 + 5 + 8 = 13`, and print `sum=13`.
4. Run the subtraction fold from initial value `20` over `[5, 3]`. Either library branch computes `20 - 5 = 15`, then `15 - 3 = 12`, giving `fold=12`.

<!-- python -->

1. `partial(add, 3)` creates a shift function equivalent to `3 + x`.
2. The lazy `filter` passes `2` because it is even and `5` because the predicate accepts it explicitly. `1` and `3` fail the predicate.
3. `map` applies the shift only to those two values when `list` consumes the pipeline. The list `[5, 8]` prints `mapped=5,8`.
4. `sum` adds the two values for `sum=13`.
5. `reduce(sub, [5, 3], 20)` subtracts from the seed in order, producing `15` and then `12`, so print `fold=12`.
