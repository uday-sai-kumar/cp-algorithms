## Put a type parameter on stored state

A batch stores a fixed sequence of items for later indexing. A type parameter describes which item type will come out. This makes a batch of readings and a batch of names share the same interface without weakening the return type.

`template<class T, std::size_t Capacity>` is a C++ class template. Its second parameter is a constant value. `Batch<int, 3>` and `Batch<int, 4>` are distinct types, each containing its corresponding `std::array`. In `Batch{std::array{5, 8, 13}}`, class template argument deduction uses the constructor to infer both template arguments. You can still spell them out when doing so clarifies an interface. Class template definitions are commonly visible in headers where callers instantiate them.

Python `class Batch(Generic[T])` defines a generic class understood by static checking tools. The explicit forms `Batch[int](...)` and `Batch[str](...)` specify the element types. `tuple(values)` materializes the iterable once. Types and lengths are not enforced by the annotation at runtime. A separate length check would be appropriate if length were an external contract. Python 3.12 introduced newer type parameter syntax. The sample uses `Generic` for Python 3.10 compatibility. [Python generics](https://docs.python.org/3.10/library/typing.html#generics)

## Watch storage and borrows

The C++ class owns its array. `at` returns a const reference and checks bounds. The reference depends on the batch remaining alive. Store a copy when the result needs an independent lifetime. The Python tuple stores references to the input items and `at` returns the selected object. The tuple prevents replacing stored slots but does not freeze mutable items in them.

A mutable generic container should normally be invariant in its item type. If a `Box[Dog]` were accepted wherever a writable `Box[Animal]` was expected, the recipient might insert a cat into a box that promises dogs. A read-only interface has more room to support covariance. Use it when callers only consume values.

<!-- example -->

## Exercises and solutions

1. Try accessing index 3 of the integer batch. C++ `std::array::at` throws `std::out_of_range`. The Python method explicitly raises `IndexError`.
2. Permit clients to see Python batch items in a loop. Implement `__iter__` by returning `iter(self._values)` and annotate its result `Iterator[T]`.
