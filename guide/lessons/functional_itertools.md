## Bound streams and combine iterables

`count(start, step)`, `cycle(iterable)` and `repeat(value, times)` create streams. With no `times`, `repeat` is infinite. `cycle` caches the values from its source, so use a finite input when cycling. `islice` skips and takes positions without materializing the input, accepts only nonnegative indices, and advances the shared input. `chain` joins streams and `chain.from_iterable` flattens one level. `zip_longest` continues until the longest input finishes, using `fillvalue` for exhausted inputs. Normal `zip` stops at the shortest input, and `zip(..., strict=True)` raises on unequal lengths in Python 3.10. [Python itertools](https://docs.python.org/3.10/library/itertools.html), [Python zip](https://docs.python.org/3.10/library/functions.html#zip)

## Select, accumulate and group

`compress(data, selectors)` keeps items with truthy selectors, and `filterfalse(pred, data)` keeps items failing the predicate. `takewhile` emits the matching prefix and consumes the first failing item. `dropwhile` consumes the matching prefix and then yields all remaining input. `starmap(f, rows)` calls `f(*row)` for each row. `accumulate` emits running results and can include an explicit initial value. `pairwise` yields adjacent overlapping pairs in Python 3.10, with no result for an input of length zero or one.

`groupby(data, key=...)` groups consecutive runs. Sort first if every occurrence of a key must appear in one group. Each group is a view over the same underlying input. Consume it before advancing the outer iterator, or save it as a list. `tee` creates independent consumption positions over one input, buffering items until every copy passes them. A large lag can cost as much memory as materialization. In C++23, `views::chunk_by` splits when an adjacent-pair predicate fails. That condition is a relation between neighboring elements. Test `__cpp_lib_ranges_chunk_by` before relying on the library feature. [C++ chunk-by view](https://eel.is/c++draft/range.chunk.by)

## Enumerate combinatoric choices

`product` makes Cartesian tuples and first stores its input pools. `permutations(pool, r)` generates ordered selections without reuse, while `combinations(pool, r)` selects increasing input indices. `combinations_with_replacement` permits repeating an index. Equal values at different indices can produce repeated tuples. Output sizes grow as products, permutations or binomial coefficients, so bound small examples and estimate output before running. In C++ a nested loop over increasing indices expresses `combinations(pool, 2)`, and general `r` can use recursive or iterative index selection.

<!-- example -->

## Exercise and answer

What runs does `groupby([2, 2, 1, 2])` produce? The keys are `2, 1, 2`, with lengths `2, 1, 1`. Sorting before grouping produces counts for just `1` and `2`. For a rolling sum of length `k`, keep a deque and running sum, remove the oldest value when the window is full, then insert the next value. This gives `O(n)` time and `O(k)` memory.
