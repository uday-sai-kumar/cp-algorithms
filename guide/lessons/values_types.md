## The type determines the operations

A **value** is a piece of data such as the integer `19`, the decimal approximation `3.75`, or the text `"19"`. Its **type** determines supported operations and their behavior. Adding the integers `19` and `1` gives `20`. Concatenating the strings `"19"` and `"1"` gives `"191"`. A number read as text needs parsing before you can add it to a sum.

A C++ declaration gives an object a type. `int score = 19;` declares an integer and `auto score = 19;` deduces the same type from the initializer. Later assignment stores a value in that same type. Python assignment binds a name to an object. Reassigning a name can make it refer to a different type, so `score = 19` followed by `score = "19"` is possible. An annotation such as `score: int` documents an expectation for humans and type checkers. Ordinary Python assignment does not enforce it at runtime. [Python data model](https://docs.python.org/3.10/reference/datamodel.html#objects-values-and-types).

## Parse text at the input boundary

The C++ example uses `std::from_chars` to parse a bounded character range. The result has an error code and a cursor. A complete-token parser checks both. For example, parsing `"42x"` can successfully consume `42` and leave the cursor at `x`. An out-of-range result is an error even if every character is a digit. The integer overload begins at the supplied address and allows a leading minus sign for signed inputs. Remove leading whitespace before passing the token. [C++ from_chars reference](https://en.cppreference.com/cpp/utility/from_chars).

Python `int("-19")` returns an integer. `int("42x")` raises `ValueError`. Python's built-in parser also accepts surrounding whitespace, so add explicit format validation when the exact spelling matters. In contests, token extraction usually handles whitespace separately. [Contest input and output](io.html).

<!-- example -->

## Convert only when the value fits

The example converts `-3.75` to `-3` in both languages. Truncation toward zero drops the fractional part. C++ requires the result of a floating-to-integer conversion to fit in the destination integer type. For a bounded real measurement, check that bound before applying a cast. A C++ braced initializer rejects narrowing such as assigning `3.75` to an `int`. An explicit conversion states that losing the fraction is intentional. Python integers can hold a much larger result, but converting from a float cannot recover digits that the float already rounded away. [C++ implicit conversions reference](https://en.cppreference.com/cpp/language/implicit_conversion), [Numeric precision and bit operations](precision_bits.html).

## Exercises and solutions

1. What happens if the example parses `"-19kg"`?
   **Solution.** The C++ cursor stops at `k`, so the full-token check rejects it. Python's `int` raises `ValueError`.
2. What integer comes from converting `2.99` and `-2.99`?
   **Solution.** The results are `2` and `-2`. For rounding down to the nearest integer, use a floor operation instead.
