1. `lookup("blue")` returns an engaged `std::optional<int>` holding zero. Its `value_or(-1)` returns the present zero and the program prints `blue=0`.
2. `lookup("red")` returns `std::nullopt`. Its `value_or(-1)` uses the fallback and prints `red=-1`.
3. `parse_score("42")` accepts the length and digits. The loop accumulates 4 and then 42. The value is at most 100, so the variant holds the integer 42.
4. With `__cpp_lib_expected >= 202202L`, the success variant becomes an engaged `std::expected<int, ParseError>` holding 42. On the fallback path, `std::get_if<int>` returns a non-null pointer into the variant. Both paths print `score=42`.
5. `parse_score("101")` accumulates 1, 10, then 101. The upper-bound check returns `ParseError::invalid_score` as the variant's error alternative.
6. The error becomes `std::unexpected(ParseError::invalid_score)` when expected is available. On the fallback path `std::get_if<int>` returns null. Both paths print `invalid score`.

<!-- python -->

1. For `blue`, `lookup` returns the integer 0. The `is None` test is false, so the program prints `blue=0`.
2. For `red`, `lookup` returns `None`. The `is None` test selects the fallback and prints `red=-1`.
3. The string `"42"` passes the length, ASCII and decimal checks. `int(text)` gives 42 and the upper-bound check accepts it.
4. `print_score` sees an integer instead of a `ParseError` and prints `score=42`.
5. `"101"` passes the same format checks. Its integer 101 exceeds 100, so `parse_score` returns `ParseError("invalid score")`.
6. `isinstance` selects the error branch and `print_score` prints the object's message, `invalid score`.
