## Decide which block runs

A branch chooses one path based on a condition. C++ uses braces for a block. Python uses consistent indentation. A sequence of `if`, `else if` or `elif`, and `else` branches runs the first applicable block. Order overlapping conditions from specific to general. For example, if multiples of both 3 and 5 get a special label, check divisibility by 15 before checking either divisor on its own.

The sample classifies integer status codes. A C++ `switch` can branch on an integral or enumeration value. Here cases 200 and 204 share the same return statement. A case body that reaches the next label without transferring control falls through to that body, so use `break` or `return` when a case should finish. Python's `match` evaluates patterns in order and executes one matching case. Python 3.10 introduced `match`. An OR pattern such as `case 200 | 204:` accepts either literal. A bare new name in a pattern captures the value. A qualified name such as `Status.OK` can express a value pattern. [Python control flow tutorial](https://docs.python.org/3.10/tutorial/controlflow.html#match-statements).

## Iterate over the intended range

A `for` loop can traverse container elements or generate indices. C++ range-based `for` visits the elements of a range. In `for (int i = 1; i < 8; ++i)`, the initialization starts at 1, the comparison checks the bound, and the increment advances `i`. Python `range(1, 8)` yields the same indices and excludes 8. Use index loops when positions matter and element loops when you need only values.

A `while` loop repeats as long as its condition holds. Pick it when the number of iterations depends on ongoing state, such as a queue becoming empty. Check that at least one state update makes eventual termination possible. Inside a loop, `continue` skips the remainder of the current iteration and `break` exits the closest active loop.

<!-- example -->

## Trace the stopping state

The sum loop skips even numbers and adds 1, 3, and 5. Its running sums are 1, 4, and 9. Reaching 9 breaks the loop before 7 is considered. Tracing three columns, current index, accumulated value, and action, makes a boundary error easier to spot. In a contest loop over test cases, reset the running state inside that loop whenever cases are independent. [Contest input and output](io.html).

## Exercises and solutions

1. Change the sum target from 9 to 10. What is printed?
   **Solution.** The loop continues after reaching 9 and adds 7, so it prints 16.
2. Write a test for the default status branch.
   **Solution.** Pass a value other than 200, 204, or 404 and expect `other`. The sample already uses 500 for this case.
