1. Define `triangular(n)` as `n * (n + 1) / 2`. Its `constexpr` declaration allows it to run in a constant expression.
2. During compilation, the first `static_assert` evaluates `0 * 1 / 2 = 0`. The second evaluates `5 * 6 / 2 = 15`. Both conditions pass, so the compiler can produce the executable.
3. Running the executable enters `main` and uses the same function with `n = 5`. The intermediate product is 30 and division gives 15.
4. The stream inserts the text label and the result, producing `triangular=15`. The compile-time assertions produce no output.

<!-- python -->

1. Define `triangular(n)` with `//`, so the division produces an integer for the integer operands in this program.
2. Running the script normally enters the main guard. The first assertion calls the function with 0 and checks that `0 * 1 // 2` is 0.
3. The second assertion evaluates `5 * 6 // 2` to 15. If either equality failed, the script would raise `AssertionError` before printing in a normal run.
4. The f-string calls `triangular(5)` again, inserts 15, and prints `triangular=15`. Python performs these checks during execution.
