## Sort records by a key

A record has multiple fields, such as a score and name. A **key function** or **projection** extracts the field used for ordering. The examples sort by score. Stable sorting preserves the earlier relative order of equal-score entries. That is why `maya` appears before `dev` after both are grouped at score 7. Python's sort is stable. The C++ example explicitly uses `std::ranges::stable_sort`.

In C++, a custom comparator expresses a strict order with respect to its keys. For a numeric ascending comparison, use `a < b`, since equal values should compare false in both directions. Using `a <= b` violates the ordering requirements. In Python, a tuple key such as `(-score, name)` sorts by decreasing score and breaks ties by increasing name. A matching C++ tuple or comparator can express the same order. [Generic functions and stable record sorting](generic_records.html).

## Search the boundary in the same order

On an ascending list of keys, the first key greater than or equal to a target is the **lower bound**. In the sample, score 7 begins after score 5. C++ `lower_bound` returns an iterator. Python `bisect_left` returns an insertion index. Examine the result before assuming the key exists. An end iterator or an index equal to the length means there is no key at the boundary. A boundary at a larger score means the target is absent even though insertion has a valid position.

Both passes must use compatible ordering. After sorting records by name, a binary search by score is unsupported unless score keys happen to form the required sorted sequence. When `bisect_left` receives a key function, it applies that function to the records. Supply the target as the key value itself, here the integer 7. [Python bisect reference](https://docs.python.org/3.10/library/bisect.html#bisect.bisect_left), [Binary search](../reference/num_methods/binary_search.html).

<!-- example -->

## Account for preprocessing and queries

Sorting pays for the order once. For the C++ stable sort, budget O(n log n) comparisons when there is enough extra memory and O(n log² n) comparisons otherwise. [C++ stable sort complexity](https://en.cppreference.com/cpp/algorithm/ranges/stable_sort#Complexity).

Each independent boundary lookup on a vector or list costs logarithmically many comparisons or probes. A sorted vector is useful when there are many lookups and few insertions. Inserting into its middle moves later items. If you need only one best result, a direct linear scan can cost less than sorting. If you want joined ranges of duplicate keys, use a lower bound and an upper bound for the same target.

## Exercises and solutions

1. Find the lower-bound index for score 6 in the sample.
   **Solution.** It is index 1, where score 7 begins. A separate equality check confirms that score 6 is absent.
2. Which interval contains every score of 7?
   **Solution.** The lower bound for 7 is 1 and the upper bound is 3. The half-open interval `[1, 3)` includes both equal-score records.
