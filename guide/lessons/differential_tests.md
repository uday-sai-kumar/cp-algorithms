## Build an independent oracle

A **test oracle** computes or otherwise supplies the expected answer. When optimizing an algorithm, first write a deliberately simple implementation for small inputs. Build the oracle from the problem's definition so it is less likely to share the optimized code's mistake.

The sample counts pairs of indices `i < j` whose values add to a target. The quadratic oracle enumerates every such pair. The faster implementation scans the values left to right, stores counts of previous values, and looks up the complement of the current value. For each index `j`, the answer increases by the number of previous indices with value `target - values[j]`. Then it inserts the current value, so no index pairs with itself. The fast method takes expected O(n) time with hashing and O(n) auxiliary storage.

## Design useful cases

| Case | Reason to include it |
| --- | --- |
| Empty or minimum-size input | Exposes invalid initialization and off-by-one bounds |
| Repeated values | Verifies counting by index and avoids accidentally treating a multiset as a set |
| Negative and extreme values | Reveals complement arithmetic and overflow issues |
| All elements equal | Exercises worst-case ties and duplicate runs |
| Generated small arrays | Reaches combinations missed by hand-picked examples |

Check C++ arithmetic before subtracting or adding. The sample promotes to `int64_t` before computing the complement. An adequately wide result type matters as well. The maximum pair count for `n` items is `n(n-1)/2`. Confirm the constraints before using a machine-width counter.

## Reproduce and shrink failures

The demo deliberately uses the same 32-bit generator recurrence in both programs so seed 42 yields the same stream. C++ casts the new state to `uint32_t`. Python takes the remainder modulo `2**32`. Common library generators and sampling APIs do not automatically produce identical streams across languages. For cross-language tests, save the cases or define a shared generation procedure.

On failure, print the actual input, expected result, and observed result. Preserve the smallest failing fixture in the test suite. Try removing elements, shortening strings, or reducing magnitudes while preserving failure. A useful regression test survives changes to the generator.

Independent useful properties provide a second layer. For this problem, permuting the input preserves the count. Appending a value `x` exactly adds the count of earlier values equal to `target - x`. The count lies between zero and the number of index pairs. Run large tests after proving the fast algorithm against small inputs, so resource bounds and arithmetic receive separate attention.

<!-- example -->

## Practice

1. Why can the optimized program give a wrong count if it inserts the current value before asking for the complement?
2. What should you record when a random input causes a failure?

**Answers.** For a value equal to its complement, inserting it early counts a pair with itself. Record the concrete data, expected and actual values, and a seed or reproduction command. Add the minimized failing case to the deterministic suite. See [Unit tests](unit_testing.html).
