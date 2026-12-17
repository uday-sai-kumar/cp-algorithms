1. Run both counters on the empty case. Neither finds a pair, so the first comparison succeeds with 0.
2. Test `{1, 1, 1}` with target 2. The brute force enumerates the three distinct index pairs. The fast version looks up the complement 1 before inserting the current item, adding 0, 1, and 2 previous matches. Both return 3.
3. In `{-2, 0, 2, 2}` with target 0, each 2 matches the earlier -2. The lone zero has no earlier zero, so both versions return 2.
4. Start the generator at state 42. The first update gives state 1083814273 and `state >> 16` gives 16537. Its remainder modulo 16 is 9, the first generated length. The next samples produce `[-5, -2, 5, -4, 4, 4, 3, -5, 4]` and target 3.
5. On that generated case, only the zero-based pair `(1, 2)` adds to 3. The fast loop finds the earlier -2 when it processes 5. Widening before subtraction or addition keeps the C++ arithmetic safe for ordinary `int` inputs to the counters.
6. Continue through the other 299 generated cases. A mismatch would print diagnostic details and throw. Every comparison succeeds, so the three explicit cases plus 300 generated cases give `matched=303`.

<!-- python -->

1. Check the empty list with target 0. The nested loop has no index pairs, and the fast loop has no values to visit, so each returns 0.
2. On `[1, 1, 1]` with target 2, the brute force adds three true comparisons. `seen.get(1, 0)` returns 0, 1, and 2 on successive visits, before the current 1 is counted. These contributions also sum to 3.
3. For `[-2, 0, 2, 2]` the running count stays at 0 after -2 and 0, then increases to 1 and 2 because both copies of 2 see the preceding -2.
4. `sample()` updates the enclosing `state` using `nonlocal` and reduces it modulo `2**32`. From seed 42, its first returned value is 16537, giving length 9. The first list is `[-5, -2, 5, -4, 4, 4, 3, -5, 4]` and the target is 3.
5. Both counters find one pair in that generated case, from -2 at index 1 and 5 at index 2. Repeating the checks for all 300 generated cases raises no `AssertionError`.
6. After all three explicit cases and 300 generated ones match, the final f-string prints `matched=303`.
