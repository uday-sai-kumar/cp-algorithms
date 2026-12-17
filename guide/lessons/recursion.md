## Maintain the same invariant with two forms

The iterative sum keeps a running total. Before processing index `i`, that total equals the sum of all entries before `i`. Adding the next element extends the part already processed. The base value is zero, the identity for addition. After the loop visits every entry, the invariant gives the sum of the complete sequence.

The recursive sum uses a contract for a smaller problem. Return the sum of a selected interval. If the interval is empty, return zero. If it contains one element, return that element. Otherwise split near the middle, obtain each half's sum, and add them. At every non-base case, the children cover disjoint pieces of the parent with no gap. Each child is shorter, so the calls reach a base case. [Functions, arguments, and results](functions.html).

## Track the frame and data costs

A **call frame** holds the state of one active call. The two recursive calls use one call path of depth proportional to `log n` because each split halves its input. There are still a linear number of calls across the entire call tree. Both algorithms take linear time for fixed-width values with inexpensive addition. The loop needs a constant-size accumulator and the recursive version needs logarithmically many pending frames.

C++ `std::span<const int>` is a view over existing contiguous elements. `first` and `subspan` form smaller views, so splitting does not copy the input. The Python closure uses absolute start and stop positions. Repeatedly slicing both halves would copy their elements at every level and increase the work in this sum. Keep the original storage alive for all C++ spans that refer to it. [Ranges, generators, and prefix sums](ranges.html).

<!-- example -->

## Choose a depth that can run

Recursion often matches the structure of a problem, such as a divide-and-conquer algorithm or tree recurrence. A linear chain of recursive calls can exhaust the Python recursion limit or the C++ process stack. When a long chain is expected, use a loop or an explicit stack that stores the state you need to resume. In the sum, rearranging the operations also changes which intermediate sums occur. For C++ signed integers, ensure that each evaluated partial sum fits. Floating-point sums can vary with grouping because rounding takes place after operations.

## Exercises and solutions

1. Trace the two halves of `[4, -3, 7, 1]`.
   **Solution.** The left half sums to 1, the right half to 8, and the parent combines them to obtain 9.
2. Why do the recursive examples return zero for an empty interval?
   **Solution.** An empty sequence contributes nothing to a sum. Zero supplies a valid base result and preserves the addition invariant.
