## Model counts and balances

Construct `Counter(iterable)` to count hashable items, or initialize it from a mapping or keyword counts. As a `dict` subclass it supports ordinary mapping access and mutation. Reading `counter[key]` for a missing key returns zero without insertion. `get` retains ordinary dictionary behavior, so `get(key)` can return `None`. Count zero and missing count are equivalent for Counter comparisons in Python 3.10, but membership still distinguishes them. Assigning zero keeps an entry and `del` removes its entry. `fromkeys` is unsupported. [Python Counter](https://docs.python.org/3.10/library/collections.html#collections.Counter)

## Frequency API

`update` adds counts from a mapping or increments occurrences from an iterable. `subtract` subtracts and preserves zero and negative balances. `total()` sums stored counts in Python 3.10+. `elements()` yields entries repeated by positive integer counts and skips counts below one. Its cost is proportional to the stored entries and the number emitted. `most_common(n)` lists up to `n` highest counts and breaks ties in first-encounter order. Omitting `n` lists every entry, including any nonpositive counts. Ordinary lookup and single-key updates have the same hash-table cost model as `dict`.

## Positive multiset algebra

`a + b` adds, `a - b` subtracts, `a & b` takes per-key minima and `a | b` takes maxima. Results retain positive counts only. Unary `+a` keeps counts above zero, and `-a` turns negative balances into positive quantities. Equality and subset comparisons treat missing counts as zero in Python 3.10. Keep a distinct count type for signed balances if applying multiset operators would discard meaningful information. In C++ use a map of counts for signed frequency arithmetic or a `multiset` when ordered individual occurrences matter. [Python Counter examples](https://docs.python.org/3.10/library/collections.html#collections.Counter)

<!-- example -->

## Exercise and answer

Create a counter from `'aba'` and subtract `'bcc'` with `subtract`. Which keys remain? The counter has counts `a: 2`, `b: 0` and `c: -2`. The method returns `None`, so retain the original counter. `total()` is zero, while unary `+` produces only `a: 2`.
