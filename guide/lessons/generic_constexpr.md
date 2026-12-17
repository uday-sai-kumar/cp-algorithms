## Distinguish when a value is computed

A square table is deterministic and small. You can construct it once and reuse it for every query. C++ can ask for a compile-time guarantee on that construction. A C++ `constexpr` function may be called with values available at runtime as well as during constant evaluation. Initializing a `constexpr` variable requires a constant expression, so `constexpr auto table = squares<6>();` forces validity in that context. The template size is a compile-time argument and determines the array type. [C++ constant evaluation](https://eel.is/c++draft/expr.const)

A `consteval` function requires its ordinary calls to yield a compile-time value. The `one_based(3)` call shows this difference. `constinit` is another specifier for static or thread storage duration variables. It requires static initialization but still permits mutation if the type and declaration permit it. `if constexpr` discards a branch according to a compile-time condition and can make template cases depend on their types. It differs from testing whether execution is currently constant-evaluated.

Python constructs `TABLE` when the interpreter executes the module body. `Final` tells type checkers that the name should not be reassigned. The runtime tuple keeps its element references fixed, and the stored integers themselves are immutable. A static Python annotation does not turn a function call into C++-style constant evaluation. [Python Final](https://docs.python.org/3.10/library/typing.html#typing.Final)

## Bound the computation

The C++ sample caps the size at 65,536 so every stored square fits in 32 unsigned bits. Both table constructions perform O(N) work and store O(N) integers. With the required constant expression, the C++ compiler pays the construction cost at build time. Large lookup tables can increase build time and binary size. Compute a value directly for sparse queries or choose runtime construction when size depends on input.

The program also performs a lookup using `query`, an ordinary C++ variable. Compile-time construction and runtime indexing coexist. `at` checks the index bounds.

<!-- example -->

## Exercises and solutions

1. Can `one_based(query)` replace `one_based(3)` in the sample? The ordinary non-constant variable `query` cannot supply the required immediate constant expression. Use a `constexpr` index or a regular `constexpr` function if the operation must also accept runtime input.
2. Design a Python table for many repeated queries with an input-dependent maximum. Construct `squares(maximum + 1)` once after reading the bound and pass the tuple to the query function.
