1. `main()` passes the array `[4, -3, 7, 1]` as a read-only span to the iterative function. The span views the original elements.
2. The accumulator begins at `0`. After adding `4`, `-3`, `7`, and `1`, the totals are `4`, `1`, `8`, and `9`. The function returns `9`, which prints on the first line.
3. The recursive function receives the four-element span. `middle` is `2`, so the span splits into `[4, -3]` and `[7, 1]`. Each half splits into two one-element spans.
4. The one-element base cases return `4`, `-3`, `7`, and `1` for their respective spans. The empty-span case would return `0`. All leaves in this run contain an element.
5. The calls for the left and right halves return `4 + (-3) = 1` and `7 + 1 = 8` respectively. Combining those returns gives `1 + 8 = 9`, which prints on the second line.

<!-- python -->

1. `sum_iterative` receives `[4, -3, 7, 1]` and sets `total = 0`. The four additions advance it through `4`, `1`, `8`, and `9`, so the first `print` writes `9`.
2. The recursive wrapper calls `total(0, 4)`. It divides that half-open interval at index `2`, so the two recursive intervals are `[0, 2)` and `[2, 4)`.
3. The left half reaches the intervals `[0, 1)` and `[1, 2)`. Their one-element checks return `4` and `-3`, so `total(0, 2)` returns `1`.
4. The right half reaches `[2, 3)` and `[3, 4)`. Those base cases return `7` and `1`, so `total(2, 4)` returns `8`. A zero-length interval would return `0`.
5. The top-level interval combines `1` and `8` and returns `9`. The second `print` writes `9`.
