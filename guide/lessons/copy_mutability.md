## Understand the unit being copied

A **mutable** object can change after construction. Lists and vectors are mutable containers. A Python `tuple` or `str` is immutable, but a tuple can contain a list whose elements still change. In C++, a `const` access path prevents mutations through that access path. A const reference can observe changes made through another legitimate mutable alias when the underlying object itself is mutable.

A copy can have independent outer storage while still sharing referenced elements. Python `rows.copy()` or `list(rows)` copies the outer list. Its elements continue to refer to the same inner row lists. When each row contains integers, `[row.copy() for row in rows]` copies both levels that can be edited. For a general nested Python structure, `copy.deepcopy` tries to copy components recursively. Use it when you need that semantics and can afford to traverse the structure. [Python shallow and deep copies](https://docs.python.org/3.10/library/copy.html).

## Inspect what the container stores

The C++ sample stores vectors as values inside another vector, so `auto independent = grid;` copies each inner vector and its contents. If the outer vector instead stored pointers or shared handles, those handles would be copied according to their own rules. For example, copying a `shared_ptr` keeps shared ownership of its existing object. Check the element type before assuming that all storage is independent. [Interfaces, dispatch and composition](oop_polymorphism.html).

In both samples, `first_row` designates an existing row, so editing its element updates the original grid. The separate snapshot retains the original element. In C++, the row reference borrows from the outer vector. Inserting rows can reallocate the outer vector and invalidate references to its elements. Obtain the row reference again after an operation that can invalidate it.

<!-- example -->

## Allocate independent rows deliberately

Python `[[0] * width] * height` repeats a reference to the same mutable row. One element assignment then appears in every row. Use `[[0] * width for _ in range(height)]` to build an independent list each time. In C++, constructing a vector of identical row vectors from a value makes independent copies, because the element type is a vector. Both correct grid constructions use storage proportional to the number of cells.

## Exercises and solutions

1. Predict the result of `bad = [[0] * 2] * 3` followed by `bad[1][0] = 7`.
   **Solution.** The value appears in all three first columns. Build the outer list with a comprehension to make independent rows.
2. In C++, change `auto independent = grid;` to `auto& independent = grid;`. What changes?
   **Solution.** Both names denote the original. The line labeled `copy row` now also shows 9.
