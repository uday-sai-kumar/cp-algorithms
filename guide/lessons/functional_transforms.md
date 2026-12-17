## Select and transform

Python `map(f, iterable)` lazily transforms items. With multiple inputs it applies one value from each and stops at the shortest. `filter(pred, iterable)` keeps items whose result is truthy, and `filter(None, iterable)` keeps truthy items themselves. A comprehension usually reads clearly when filtering and transforming in one place. `operator.itemgetter`, `attrgetter` and `methodcaller` turn common lookups and calls into reusable callables. [Python built-in functions](https://docs.python.org/3.10/library/functions.html), [Python operator](https://docs.python.org/3.10/library/operator.html)

C++ provides `transform`, `copy_if`, `remove_if` and their ranges forms, as well as lazy `views::transform` and `views::filter`. `remove_if` rearranges retained elements and returns a boundary for erasing the tail. Container-specific `std::erase_if` can perform the full removal. Output-based algorithms need an adequate destination or an iterator such as `std::back_inserter`. Know whether a stored lambda captures a value or borrows a reference before returning it from a function. [C++ modifying algorithms](https://eel.is/c++draft/alg.modifying.operations)

## Fold in the intended order

`functools.reduce(f, items, initial)` applies `f` left to right to an accumulator and the next value. Without `initial`, it uses the first item and rejects an empty input. Prefer `sum`, `min`, `max`, `any` or `all` when the problem is a direct match. C++ `std::accumulate` also folds left. Use an initial value of the intended accumulator type, such as `0LL` for wide integer sums. `std::reduce` can regroup and reorder work, so use an operation that tolerates that. C++23 `std::ranges::fold_left` supplies range-based left folds where `__cpp_lib_ranges_fold` is supported. [Python reduce](https://docs.python.org/3.10/library/functools.html#functools.reduce), [C++ generalized numeric operations](https://eel.is/c++draft/numeric.ops), [C++ folds](https://eel.is/c++draft/alg.fold)

## Bind and reuse callables

Python `partial` binds positional and keyword arguments, and `partialmethod` adapts this to method descriptors. C++ lambdas make binding explicit, with `bind_front` and feature-tested C++23 `bind_back` as alternatives. Use `cache` for unbounded memoization or `lru_cache(maxsize=...)` for bounded reuse. Cached calls require hashable arguments, can retain their inputs and return values, and distinguish some calls with differently ordered keyword arguments. `cache_info` reports hits and misses, and `cache_clear` resets state. Use `cached_property` for a value computed once per eligible instance. `wraps` preserves wrapped function metadata, `singledispatch` dispatches from the type of the first argument, and `cmp_to_key` adapts a comparison function for a key-based API. [Python functools](https://docs.python.org/3.10/library/functools.html)

<!-- example -->

## Exercise and answer

Evaluate left subtraction on `20, 5, 3` with no explicit seed. The result is `(20 - 5) - 3`, or 12. A reordering numeric reduction is unsafe here because subtraction is neither associative nor commutative. For an empty sum, supply zero and avoid a special case.
