## Start every object with a meaningful value

**Initialization** establishes an object's initial value. Use `int rounds{};` or `int rounds = 0;` for a counter in C++. A plain automatic local `int rounds;` leaves it uninitialized. Reading such a local before storing a value has undefined behavior under C++23. Python has no useable local value before assignment. Attempting to read a name before binding it raises an error such as `NameError` or `UnboundLocalError`. To start a counter at zero, assign `rounds = 0`.

An initial value also expresses the algorithm's invariant. A running count starts at zero because no items have been processed yet. A running minimum has no observed candidate until the first item. A dedicated empty state keeps these two cases clear.

## Separate a result from its absence

C++ `std::optional<int>` has two states. It can contain an integer or be empty. A default-constructed optional is empty and `std::optional<int>{0}` is full. Use `has_value()` or `if (score)` to test whether it contains a value. The `value()` member throws on an empty optional. The `value_or(fallback)` member returns the stored value or the given fallback. Ordinary argument expressions are evaluated before `value_or` runs, so use an explicit branch when computing the fallback is expensive. [C++ optional reference](https://en.cppreference.com/cpp/utility/optional).

In Python, `int | None` describes either an integer or the singleton `None`. Use `score is None` when checking for absence. A truth test also treats legitimate values such as `0` and an empty collection as false. Consequently, `score or 12` replaces zero with 12. The sample preserves zero and applies the fallback only to absence. [Python truth value testing](https://docs.python.org/3.10/library/stdtypes.html#truth-value-testing).

<!-- example -->

## Design the absence contract first

A shortest-path result can use an empty slot for a still-unreachable vertex. A parser can use absence for an invalid optional field. Choose the representation before writing the update rule, and keep absence in the type passed between functions. A sentinel such as `-1` can be appropriate when all valid values are nonnegative and the API specifies that convention. In scores that allow negative values, the same sentinel conflicts with ordinary data.

## Exercises and solutions

1. A search returns index zero for the first element and an empty result when no element matches. Which condition distinguishes them?
   **Solution.** In C++, use `answer.has_value()` with `std::optional<std::size_t>`. In Python, use `answer is not None` with `int | None`.
2. Store the smallest number seen in an input sequence that may be empty.
   **Solution.** Start with absence. For each number, replace the stored result if it is empty or the new number is smaller. Return the result as an optional to preserve the empty-sequence case.
