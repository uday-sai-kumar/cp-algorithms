## Grouping and evaluation

An **expression** computes a value. A statement performs an action such as initializing an object, looping, or returning a result. Operator precedence determines grouping. For example, `2 + 3 * 4` groups as `2 + (3 * 4)` and gives 14. To express `(2 + 3) * 4`, write the parentheses. Parentheses establish which values belong together. They do not generally impose an evaluation order on separate side-effecting operands in C++. Use named intermediate results when execution order matters.

The short-circuit operators in this lesson test a guard before a dependent computation. C++ uses `&&` and `||`. Python uses `and` and `or`. The expression `denominator != 0 && 12 / denominator > 2` skips division when the denominator is zero. Python applies the same rule with `and`, though Python `and` and `or` can return one of their operand values. Compare with bitwise operators such as `&` and `|`, which compute combinations of bits and do not provide a short-circuit guard. [Python Boolean operations](https://docs.python.org/3.10/library/stdtypes.html#boolean-operations-and-or-not).

## Choose the division rule the problem asks for

For integers, let `a = b*q + r` with nonzero `b`. Both languages maintain this relationship but choose different quotients for negative values. C++ truncates `a / b` toward zero, so `-7 / 3` gives `-2` and `-7 % 3` gives `-1`. Python `-7 // 3` floors to `-3` and `-7 % 3` gives `2`. Python `/` produces true division, ordinarily a float for integer inputs.

Use the appropriate rule for grouping numbers into buckets. A bucket of width 3 based on `floor(x / 3)` places `-1` in bucket `-1`. Truncation would place it in bucket 0. The C++ sample adjusts a truncating quotient by one when the nonzero remainder and divisor have opposite signs. The Python sample computes an exact truncating quotient by dividing the absolute values and restoring the sign. It can therefore handle values whose exact quotient would be lost through a float conversion. [Integers, arithmetic, and bits](numbers.html).

<!-- example -->

## Comparisons and expression traps

Use `==` for equality. In C++, `x = 5` is also an expression, which can accidentally make `if (x = 5)` test a freshly assigned value. Compiler warnings help catch this typo. In Python, ordinary assignment with `=` is a statement. Python allows a chained comparison such as `0 <= index < length`. In C++ write `0 <= index && index < length`, using integer types with compatible ranges.

## Exercises and solutions

1. Find the truncating and floor quotient and remainder for `7` divided by `-3`.
   **Solution.** Truncation gives quotient `-2`, remainder `1`. Floor gives quotient `-3`, remainder `-2`.
2. Rewrite an index guard to make an array access conditional.
   **Solution.** For a signed index and a compatible signed size, use `0 <= i && i < n && values[i] == target` in C++. Use `0 <= i < len(values) and values[i] == target` in Python. Put the bounds checks before the read.
