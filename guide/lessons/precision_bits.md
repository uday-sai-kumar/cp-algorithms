## Derive integer bounds before choosing a type

An exact integer calculation remains exact only while its intermediates fit the representation. In C++, determine the maximum magnitude for every sum and product. A result assigned to `std::int64_t` can still overflow if both operands are narrower and the multiplication happens before assignment. To multiply two ordinary contest `int` values safely when the wide result fits, widen one operand before multiplying. Signed overflow under C++23 has undefined behavior, while addition and multiplication in an unsigned type operate modulo a power of two.

Python integers can grow to hold results exceeding a machine word. This avoids fixed-width overflow, but large values cost more time and memory. For a problem that asks for a residue, reducing intermediates modulo the required positive modulus keeps them small. C++ needs a multiplication strategy whose intermediate product fits even when the final residue is small. Compare the checked helpers in [Binary modular exponentiation](../reference/algebra/binary-exp.html).

## Work with a bit mask

A bit mask stores flags at numbered positions starting from the least significant bit. With an unsigned C++ word and valid index `i`, `1U << i` creates one set bit. The index must be nonnegative and less than the width of the promoted left operand. The sample uses `std::uint64_t{1} << 40` to make the left operand wide enough before shifting.

- `mask | flag` sets every bit that is set in `flag`.
- `mask & ~flag` clears those bits and retains the others.
- `mask ^ flag` toggles them.
- `mask & flag` tests whether any selected bit was already set.

In Python, negative bitwise results behave as if the numbers had infinitely many sign bits. To model an unsigned `w`-bit register, restrict the value to the low bits with `value & ((1 << w) - 1)`. Use `std::popcount` for an unsigned C++ integer and `int.bit_count()` in Python 3.10 to count set bits. [Python bitwise operations](https://docs.python.org/3.10/library/stdtypes.html#bitwise-operations-on-integer-types).

<!-- example -->

## Compare approximate numbers appropriately

Binary floating-point types represent a finite set of values. Decimal fractions such as 0.1 often fall between two representable binary values. A computation may therefore differ slightly from its exact mathematical answer. Choose an **absolute tolerance** near zero and a **relative tolerance** when acceptable error should scale with magnitude. A common comparison accepts values when their difference is at most the larger of those two allowances. For exact counting or equality on integer data, keep the arithmetic integral. [Python floating-point tutorial](https://docs.python.org/3.10/tutorial/floatingpoint.html).

## Exercises and solutions

1. Starting with `0b10110`, toggle bit 1. What mask remains?
   **Solution.** The bit was set and XOR clears it, giving `0b10100`.
2. A sum has up to 200,000 nonnegative entries of size at most 1,000,000,000. Does it fit a signed 64-bit integer?
   **Solution.** The largest total is `200,000 × 1,000,000,000 = 200,000,000,000,000`, below the signed 64-bit maximum. Choose a wide accumulator before adding the first value.
