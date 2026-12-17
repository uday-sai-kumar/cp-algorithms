1. Set `n = 100` and initialize `linear` and `quadratic` to zero. The counters measure iterations of the two loop bodies in source code.
2. For `i = 0`, increment `linear` to 1. The inner loop runs from `j = 1` through `99`, so `quadratic` becomes 99.
3. For `i = 1`, increment `linear` to 2 and run `j = 2` through `99`. The inner loop adds 98, bringing `quadratic` to 197. Each later outer iteration starts the inner loop one position further to the right.
4. At `i = 99`, the inner body runs zero times. The outer body has run 100 times, and the inner body has run `99 + 98 + ... + 1 + 0 = 4950` times. The two printed lines are `linear=100` and `quadratic=4950`.

<!-- python -->

1. `range(n)` produces the outer indices 0 through 99. The `linear` counter increases once per index.
2. At `i = 0`, `range(i + 1, n)` runs from 1 through 99. The underscore is an unused loop variable because the code counts visits, bringing the counters to `(1, 99)`.
3. At `i = 1` the inner range starts at 2 and adds 98 visits. The counters reach `(2, 197)`. For every `i`, the inner range contains exactly `99 - i` indices.
4. The last range, `range(100, 100)`, is empty. Summing the counts gives 4950 inner visits and 100 outer visits, so the f-strings print `linear=100` and `quadratic=4950`.
