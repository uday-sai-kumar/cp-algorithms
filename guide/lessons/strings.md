## Indexes and half-open intervals

Many languages describe an interval as `[start, stop)`, which includes the start and excludes the stop. The length is `stop - start`. Python slices use those two endpoints. C++ `string` and `string_view` use `substr(start, length)`, so translate explicitly.

| Operation | C++23 | Python |
| --- | --- | --- |
| Half-open slice `[a,b)` | `view.substr(a, b - a)` with valid endpoints | `text[a:b]` |
| Find first occurrence | `text.find(needle)`, compare with `npos` | `text.find(needle)`, compare with `-1` |
| Check substring | `text.contains(needle)` in C++23, or `find` | `needle in text` |
| Check prefix or suffix | `starts_with`, `ends_with` | `startswith`, `endswith` |
| Join fields | Add separators and append to an owning `std::string` | `separator.join(fields)` |
| Split at the first separator | Find the position and take two views | `before, sep, after = text.partition(separator)` |

The expected indices in the demo are equal because the fixture is ASCII. A C++ narrow string index counts `char` elements, usually bytes. A Python `str` index counts Unicode code points. A displayed character may still require more than one code point. For example, a letter followed by a combining accent may display as one unit. See [Unicode and bytes](text_bytes.html) for the distinction.

## The two separators in the example

For `north|east|south`, the separators are at offsets 5 and 10. The middle field starts at offset 6 and stops before offset 10. The C++ form uses `substr(6, 4)`. Python uses `text[6:10]`. Call `find` again with a start cursor after the previous separator to advance. Define what counts as valid if two separators touch, the string starts with a separator, or more separators follow. Empty fields are valid in some formats and errors in others.

Both languages use a sentinel for a failed `find`. Check before performing arithmetic. A C++ `npos` is a large unsigned value, so adding one can wrap to zero. A Python `-1` is also a meaningful negative slice index, which makes a missing separator produce a plausible wrong substring if unchecked.

## Ownership and cost

A C++ `string_view` points into storage. Taking `substr` of a view is cheap and copies no characters. A Python string slice is a string value and generally copies the selected contents. C++ `std::string::substr` also returns a new owning string. Keep the owner alive during every use of a view.

```cpp
std::string storage = "alpha|beta";
std::string_view field(storage.data(), 5);
// field is usable while storage remains alive and its character addresses stay valid.
```

Building a large output by repeated string concatenation can duplicate work. In C++, append to one owning string and reserve space when a useful estimate is known. In Python, collect pieces and join once. Treat extra delimiters and quoting consistently. For names that may contain the delimiter, use a real format parser such as the [CSV parser](data_formats.html). For repeated pattern searches on large inputs, see [the string-processing reference](../reference/string/prefix-function.html) and [text and regex](functional_text.html).

<!-- example -->

## Practice

1. How do you translate `text[10:20]` to C++?
2. Why is returning a view into a local `std::string` unsafe?

**Answers.** The C++ substring begins at 10 and has length 10. A local string is destroyed when the function exits, so the returned view would refer to storage whose lifetime has ended. Return an owning string or borrow from storage owned by the caller.
