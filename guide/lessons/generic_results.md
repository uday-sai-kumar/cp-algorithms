## Give each outcome a distinct representation

A lookup can legitimately find no value. A score parser can diagnose an input error. Represent those cases explicitly so the caller can handle a missing value separately from a bad value. Using zero as a sentinel would lose the ability to represent a real score of zero.

In C++, `std::optional<T>` contains a `T` or is disengaged. Test it before dereferencing with `*`, use `value()` to get a checked access that can throw, or supply a default with `value_or`. `std::variant<A, B>` can contain one of several types. `std::get_if<T>` tests and accesses an alternative through a pointer. `std::visit` applies a visitor to the active alternative and can help implement exhaustive handling. A variant can become valueless if certain alternative-changing operations throw, although the sample’s integer and enum alternatives avoid that issue.

C++23 `std::expected<T, E>` models success and typed failure. Construct a normal result from a `T` and an error using `std::unexpected(error)`. Test the expected object, then use `*result` for a present value or `result.error()` for a present error. `-std=c++23` sets the language mode, and support also depends on the standard library. Include `<version>` and check `__cpp_lib_expected >= 202202L` for the base API. The snapshot in this lesson uses a variant path when the macro is missing. The monadic member functions require `202211L` support. [C++ expected proposal](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2022/p0323r12.html) and [library feature macros](https://en.cppreference.com/cpp/feature_test.html)

In Python, `int | None` means a number or absence. Use `value is None` because zero is falsey. A union such as `int | ParseError` represents two explicit cases. A type checker can narrow the union after an `isinstance(result, ParseError)` check. Frozen dataclasses or enums work well for a structured error code, message, or input location. [Python typing](https://docs.python.org/3.10/library/typing.html)

## Choose a failure boundary

Use a result value when the caller can calmly branch on ordinary absence or invalid input. Exceptions can propagate an operation failure across several call frames until enough context is available to recover. Libraries can combine both where each behavior fits. Keep the contract clear about which class of failures is returned and which is raised.

<!-- example -->

## Exercises and solutions

1. Add cases for `"0"`, `"042"`, `"-1"`, and `"999"`. The first two return 0 and 42 under the parser’s digit and length rules. The last two report invalid scores.
2. Add different errors for malformed and out-of-range scores. Extend the C++ enum and return the corresponding code at each check. In Python, add a reason field or an enum to `ParseError` and choose the message from that reason.
