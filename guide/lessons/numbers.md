## Size arithmetic from the input limits

Read the constraints and write down bounds for the quantities computed. A value of one billion fits in a typical 32-bit signed integer, but its square is one quintillion. The sample widens the source value to `std::int64_t` before multiplying, so the product is evaluated in the wider type. Storing a narrow overflowing product in a wide result variable comes too late. For a sum of mixed signs, bound the magnitude of every running total.

Python uses arbitrary-precision `int` values and computes the product exactly. That does not make every calculation equally cheap. Large integers take more memory and larger arithmetic operations take more time. Use modular arithmetic for tasks that ask for residues and reduce intermediate values periodically. [Numeric precision and bit operations](precision_bits.html).

## Normalize residues and count bits

C++ integer division truncates toward zero. The raw C++ result of `-13 % 5` is `-3`. When a problem requires a remainder in `[0, m)` for positive `m`, add `m` only if the raw remainder is negative. The sample then gets 2, matching Python's `-13 % 5`. Keep the positive-modulus precondition. Division by zero is invalid, and C++ signed division also requires the quotient to fit the result type. [Expressions, operators, and precedence](operators.html).

The bit set `0b101101` has four set bits. Python reads it as an ordinary integer. C++ stores it in an unsigned mask to use `std::popcount`. With state masks, distinguish the **bit index** from the **bit mask**. Index 3 denotes the single flag `1 << 3`, whose numeric value is 8. Keep C++ shift counts in range and select a wide enough left operand.

## Use the greatest common divisor

The **greatest common divisor** of two nonzero integers is the largest positive integer dividing both. The Euclidean step replaces a pair `(a, b)` by `(b, a % b)` until the second value is zero. For 42 and 56, the sequence reaches 14. GCD is a building block for reducing fractions, detecting coprime values, and computing LCM. Divide before multiplying in the LCM formula to reduce the intermediate size. The result still needs a range check when its bounds are uncertain. [Euclidean algorithm](../reference/algebra/euclid-algorithm.html).

<!-- example -->

## Exercises and solutions

1. Convert C++'s raw residue `-19 % 7` to a residue in `[0, 7)`.
   **Solution.** The raw remainder is `-5`. Add 7 to obtain 2.
2. What is `lcm(42, 56)`?
   **Solution.** Their GCD is 14. Compute `(42 / 14) * 56` to get 168. Handle either input being zero before dividing by the GCD.
