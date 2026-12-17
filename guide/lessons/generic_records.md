## Choose a key separate from the record

A record may have several meaningful orderings. A score table ranks by score, while an index could sort the same records by name. Accepting a key function or projection keeps one sorting implementation reusable. Stability keeps records with equal keys in their initial relative order. In the runnable example Iris stays ahead of Mina because both have score 9 and Iris is first in the input.

The C++ template names the record and projection types independently. `&Result::score` is a pointer to a data member. `std::ranges::stable_sort` compares the projected scores with `std::ranges::greater{}`. The vector parameter is a value, so an lvalue caller gets a separate vector before the algorithm sorts. Returning the vector hands that local result back to the caller.

Python `sorted(iterable, key=..., reverse=True)` constructs a new list. The elements inside it are the same record objects. A `TypeVar` connects the input and result element types. The key identifies comparison data, which is computed once per input element by Python’s sort. [Python sorting HOWTO](https://docs.python.org/3.10/howto/sorting.html)

## Comparison contracts and costs

A C++ comparator must be a strict weak ordering. An element cannot compare before itself, and the ordering must be transitive. Use `>` for descending values. `>=` would make equal values compare before each other and violate the contract. The C++ algorithm can evaluate the projection repeatedly. Precompute expensive keys when their cost is significant. For N elements, stable sort takes O(N log N) comparisons when enough additional memory is available and O(N log² N) comparisons otherwise. Python sorting takes O(N log N) worst-case time and can exploit existing order. [C++ stable sort](https://eel.is/c++draft/stable.sort)

In either language, keep the key based on stable data during the sort. If equal scores should use names as a tie-breaker, include names as a secondary key in the explicit ordering. See [sorting and searching](sorting.html) for related patterns.

<!-- example -->

## Exercises and solutions

1. Append an entry for Lila with score 9. It appears after Iris and Mina and before Pavel.
2. Sort by descending score and ascending name. In Python, use the key `(-record.score, record.name)` without `reverse=True`. In C++, compare scores descending, then compare names ascending when the scores tie. This avoids negating the smallest representable integer in a general C++ score type.
