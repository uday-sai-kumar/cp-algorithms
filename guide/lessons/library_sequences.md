## Choose storage by operation

A Python `list` stores references and supports constant-time indexing and amortized constant-time end append. Inserting or deleting near the front shifts later references. A `tuple` is immutable and hashable only when all its items are hashable. A `range` describes an arithmetic progression in constant space. Python `array.array` stores typed numeric elements compactly, and `memoryview` can alias compatible buffers without copying.

C++ `std::array<T, N>` stores a fixed number of elements contiguously. `std::vector<T>` uses resizable contiguous storage except for the specialized `vector<bool>`, which can return proxy objects. `std::deque<T>` supports constant-time indexing and fast end operations without requiring contiguous storage. `std::list<T>` supports constant-time insertion or erasure at a known iterator and has linear indexing by traversal. `std::forward_list<T>` keeps only forward links. [Python sequence types](https://docs.python.org/3.10/library/stdtypes.html#sequence-types-list-tuple-range), [C++ sequence containers](https://eel.is/c++draft/sequences)

## Track ownership and lifetime

Constructing a `std::span` or `std::string_view` borrows storage. Changing an element through either an owning container or a writable span is visible through the other. Preserve the owner and the viewed elements. If a vector reallocates, every pointer, reference and iterator into its old storage becomes invalid. With enough capacity, an insertion still invalidates vector positions at or after the insertion. Erasure invalidates positions at or after the erased range. Reserve before creating the view. Discard a view if a mutation invalidates its data or makes its recorded length wrong.

A slice of a Python list makes another list with the same element references. Replacing a slot in its owner leaves the copied slot alone. Mutating an object referenced by both lists is visible from both. Iterating while modifying the owner can also skip or revisit elements. Use a copied list for an unchanged traversal or build a fresh result. [C++ vector modifiers](https://eel.is/c++draft/vector.modifiers), [Python mutable sequences](https://docs.python.org/3.10/library/stdtypes.html#mutable-sequence-types)

<!-- example -->

## Exercise and answer

Suppose a vector has reserved capacity for 20 values and contains 10. Is an iterator to index 8 safe after inserting one element at index 3? The insertion avoids reallocation, but index 8 is at or after the insertion point. Save the identity you need and find its new position. In Python, can two shallow slice copies still share a nested list? Yes, they copy references to that nested value.
