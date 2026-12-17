## Feature selection has two dimensions

Choose a language mode and a library baseline. `-std=c++23` enables C++23 parsing and semantics in a compiler that supports that mode. Facilities such as `std::print` need a standard-library implementation too. In Python, a new syntax form must parse on the target interpreter before a runtime version check can run. Keep newer syntax in version-specific source or set a matching minimum version.

The guide's runnable Python pairs use a Python 3.10 source baseline for broad judge compatibility. Choose a currently supported interpreter for new projects and consult the judge's version for a submission. In the example, Python uses matching to handle string values. The labels describe inputs to that program. C++ `if consteval` distinguishes actual constant evaluation from ordinary execution.

## C++23 language highlights

| Feature | Meaning | Use it when |
| --- | --- | --- |
| `if consteval` | Branches on whether evaluation is manifestly constant | A `constexpr` function needs different paths during constant evaluation |
| Explicit object parameter | A member function can name its object parameter, including a deduced `this auto&& self` | One definition should preserve object constness and value category |
| Multidimensional subscript | A class `operator[]` can accept multiple indices | An array view uses natural `m[i, j]` indexing |
| Extended temporary lifetime in range-for | More temporaries used in the range initializer live for the loop | Understand which objects own the range, and use a named owner where the lifetime is unclear |
| Static call and subscript operators | Eligible classes can declare those operators `static` | The operation does not need instance state |
| Library constexpr expansion | More library operations can participate in constant evaluation | Verify the exact operation and actual library support |

```cpp
#include <utility>

struct Counter {
    int value = 0;
    decltype(auto) get(this auto&& self) {
        return (std::forward<decltype(self)>(self).value);
    }
};
```

Forwarding keeps the caller's value category and const qualification. The parentheses preserve reference information under `decltype(auto)`. Use a returned reference only while the owning object is alive. This fragment requires compiler support for explicit object parameters.

## C++23 library highlights

| Facility | Header and role | Earlier or narrower option |
| --- | --- | --- |
| `std::expected<T, E>` | `<expected>`, a value or a typed error | A named result type or a tagged `variant` |
| `std::print` and `println` | `<print>`, formatting directly to output | Stream output, or supported `std::format` |
| `std::mdspan` | `<mdspan>`, multidimensional non-owning view with extents and layout | A span plus a checked row/column calculation |
| `std::generator` | `<generator>`, synchronous coroutine-backed range | Custom generator or ordinary iterator |
| `ranges::to`, `fold_left` | Materialize a range or fold it with a ranges interface | Construct a container from iterators or use `accumulate` |
| `views::zip`, `chunk`, `slide` | Lazy records, groups, or overlapping windows | Indexed loops or separate iterators |
| `std::move_only_function` | `<functional>`, movable owning callable wrapper | Store the callable directly in a template or design a move-only wrapper |
| `std::flat_map`, `std::flat_set` | Ordered associative adaptors backed by sequence containers by default | `map` / `set` or a sorted vector for immutable lookups |
| `std::byteswap`, `std::to_underlying` | Width-preserving byte reversal or access to an enum's underlying type | Explicit checked unsigned operations and casts |

Include `<version>` and guard an optional facility using its feature-test macro. For example, `#if defined(__cpp_lib_expected) && __cpp_lib_expected >= 202202L` can select a branch that uses its C++23 base API. More specific operations can have later macro values. Check the target build and keep fallback behavior semantically equivalent. [C++23 working draft](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2023/n4950.pdf) · [Library feature-test macros](https://en.cppreference.com/w/cpp/utility/feature_test.html)

## Python from 3.10 through 3.15

| Release | Language and library additions to recognize | Practical effect |
| --- | --- | --- |
| 3.10 | Structural matching, `X \\| Y` union syntax, `zip(..., strict=True)` | Use patterns for structured branching and check mismatched lengths when data should align |
| 3.11 | `ExceptionGroup`, `except*`, `typing.Self`, `tomllib`, `asyncio.TaskGroup` | Handle grouped task failures and express fluent method results cleanly |
| 3.12 | Type parameter declarations such as `def first[T](items: list[T]) -> T`, `type` aliases, more flexible f-strings, `itertools.batched` | Use `TypeVar` for source that needs to parse on 3.10 or 3.11 |
| 3.13 | Optional experimental free-threaded CPython build, `copy.replace`, `itertools.batched(..., strict=True)` | Check the interpreter build when reasoning about thread performance |
| 3.14 | Deferred annotation evaluation, template strings, multiple interpreter facilities | Use annotation inspection APIs with an evaluation policy, and distinguish `t"…"` template objects from already formatted strings |
| 3.15 | UTF-8 mode by default, immutable `frozendict`, and newer comprehension and import syntax | Specify encodings for data formats shared with older runtimes, and gate new syntax at the file or package boundary |

The Python version affects implementation details too. Free-threading changes whether pure Python threads can execute concurrently on cores. It does not remove the need to protect application invariants. Some dependencies may require a compatible build. For annotations, choose a tool that understands the target Python release and remember that runtime introspection can evaluate annotations. [Python 3.14 changes](https://docs.python.org/3.14/whatsnew/3.14.html) · [Python 3.15 changes](https://docs.python.org/3.15/whatsnew/3.15.html) · [Free-threaded Python](https://docs.python.org/3/howto/free-threading-python.html)

<!-- example -->

## Practice

1. The compiler accepts `-std=c++23`, but reports that `<mdspan>` is missing. Which layer do you inspect?
2. Can a Python 3.10 file contain 3.12-only generic syntax inside a branch conditioned on `sys.version_info`?

**Answers.** Inspect the headers and library implementation paired with the compiler. A Python module parses as a whole before running the branch, so use older syntax in the shared file or isolate the new syntax in a module only loaded by the newer interpreter.
