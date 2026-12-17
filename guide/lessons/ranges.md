## Compose operations over an input range

A **range** is a sequence of values that can be visited from a beginning to an end. A lazy transformation computes a result when an iterator requests it. The sample starts with `[3, 1, 4, 1, 5]`, filters odd values, and squares the values that pass. It produces 9, 1, 1, and 25 in that order. It does not build a separate array of squares before printing.

C++ `std::views::filter` keeps the elements whose predicate accepts them. `std::views::transform` changes what is observed during iteration. These adaptors compose through the pipe operator. A view can borrow storage, so keep the underlying range alive and respect its iterator invalidation rules. The Python generator expression produces values on demand and is exhausted as the loop consumes it. Make a list when you need indexing or repeated passes over the produced results. Keep a lazy form when you need one pass and the source should not be eagerly materialized.

The sample input contains only nonnegative values. For an oddness test that works on negative integers in both languages, use `value % 2 != 0`. A negative odd C++ value can have remainder `-1`. [Expressions, operators, and precedence](operators.html).

## Precompute when many queries reuse the same work

A **prefix sum** stores a total for each prefix length. The leading zero makes the empty prefix explicit. For `[3, 1, 4, 1, 5]`, the prefix array is `[0, 3, 4, 8, 9, 14]`. For the half-open interval `[left, right)`, subtract `prefix[left]` from `prefix[right]`. Before index 4 the total is 9 and before index 1 the total is 3, so `[1, 4)` sums to 6.

Building the prefix array takes linear time and space. Each sum query then takes constant time. If the original list changes, the same prefix array no longer describes it. For frequent updates and range sums, a structure such as a Fenwick tree maintains partial totals and updates affected positions. [Fenwick tree](../reference/data_structures/fenwick.html).

<!-- example -->

## Exercises and solutions

1. Find the sum on `[2, 5)` from the sample prefix array.
   **Solution.** Use `prefix[5] - prefix[2]`, which is `14 - 4 = 10`.
2. What happens if you loop over the sample Python generator a second time?
   **Solution.** The second loop produces no values because the generator is exhausted. Recreate it to compute the values again or materialize the first pass into a list to reuse it.
