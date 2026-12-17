## Give each function a contract

A **function** names a computation. Its contract says what input it accepts, what value it returns, and which objects it changes. The **parameters** are names in the definition. The expressions supplied at a call are **arguments**. For example, in `append_copy(original, 7)`, `original` and `7` are arguments.

C++ ordinary value parameters create local objects. The example passes an existing vector into `append_copy`, so the local vector receives a copy of the caller's elements. Use a `const std::vector<int>&` to borrow a large vector for reading, or a `std::vector<int>&` when the function should mutate the caller's vector. Passing a small scalar such as `int` by value is usually simplest. The vector copy costs time and storage proportional to its size.

Python function calls bind parameter names to the argument objects. Calling `values.append(x)` mutates the supplied list, visible to other names for that same object. Assigning `values = [x]` changes the parameter binding inside the function. The sample uses `values.copy()` before appending because the caller needs an independent list of integers. [Copying and mutability](copy_mutability.html).

## Defaults and return values

The sample's `append_copy` supplies 7 when the second argument is omitted. C++ default arguments are specified at the declaration and evaluated when used at a call. Python evaluates a default expression when the function definition runs. A constant default such as 7 is straightforward. A default list would be shared across calls that omit it. To give each call a fresh list, use `None` as the default, then allocate the list inside the function. [C++ default arguments reference](https://en.cppreference.com/cpp/language/default_arguments), [Python function defaults](https://docs.python.org/3.10/tutorial/controlflow.html#default-argument-values).

A return value sends a result to the caller. The sample uses a two-field result for minimum and maximum. C++ structured binding `const auto [low, high] = …` gives names to the two components. Python returns a tuple and unpacks it with `low, high = bounds(copied)`. Define empty-input behavior for a bounds function before exposing it. The example passes a nonempty vector or list.

<!-- example -->

## Exercises and solutions

1. Call `append_copy(original, 30)` and leave everything else unchanged. Predict the new output.
   **Solution.** The original still ends at 11. The copy ends at 30, with bounds 2 and 30.
2. Write a function that returns a sorted copy of an input list or vector.
   **Solution.** In C++, take the vector by value, sort the local vector, and return it. In Python, return `sorted(values)`. Verify that the caller's original order remains available. [Sorting and boundary search](sorting.html).
