## Distinguish code points from encoded bytes

A Unicode **code point** is a numeric identifier such as U+00E9 for é. An **encoding** specifies how to write text as a sequence of code units. UTF-8 represents this code point with the two bytes `c3 a9`. The text `café` in this example contains four code points and needs five UTF-8 bytes. Under Unicode, what a reader perceives as one written character can span several code points. For example, `e` followed by a combining acute accent is two code points. [Python Unicode HOWTO](https://docs.python.org/3.10/howto/unicode.html).

Python `str` represents Unicode text. Indexing and `len` count code points for this type. Encoding with `text.encode("utf-8")` creates a `bytes` object. Indexing that object gives an integer byte value and its length counts bytes. The reverse operation is `data.decode("utf-8")`. Decode according to a specified encoding at the boundary, or retain bytes when the problem explicitly treats input as binary.

## Read the C++ storage type

C++ `std::string` stores `char` elements. It supports byte-oriented operations for UTF-8 input but does not automatically decode code points. C++ also provides UTF-8 literals with a `u8` prefix. Since C++20 these have `char8_t` code units. A `std::u8string_view` can view them without copying. Its size still counts UTF-8 units. The sample prints the unit values as hex and counts units that start a code point, which works for its known-valid UTF-8 literal. For arbitrary byte input, a leading-byte count does not check continuation structure or validity. [C++ string literals reference](https://en.cppreference.com/cpp/language/string_literal).

<!-- example -->

## Match the problem's unit of indexing

A contest statement might explicitly limit strings to lowercase ASCII letters. In that case an offset measured in bytes agrees with a code-point offset, so direct C++ and Python indexing can implement the same algorithm. For general UTF-8, do not assume a byte index lands at the start of a code point. A visual text comparison can also require normalization. Decide which equality the problem defines before choosing whether to compare raw bytes or decoded text. See [String algorithms and encoding assumptions](strings.html).

## Exercises and solutions

1. What are the Python lengths of `"é"` and `"é".encode("utf-8")`?
   **Solution.** One code point and two bytes.
2. Predict the code-point and UTF-8 byte counts of the sequence `"e\u0301"`.
   **Solution.** There are two code points. ASCII `e` uses one byte and the combining mark uses two, for three total. It can display as one accented letter.
