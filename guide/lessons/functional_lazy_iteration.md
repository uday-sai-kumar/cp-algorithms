## Iteration protocol and generator state

A Python iterable produces an iterator via `iter(obj)`. An iterator returns itself from `iter`, advances with `next`, and signals exhaustion with `StopIteration`. `next(iterator, default)` supplies a fallback on exhaustion. A generator function retains local state across each `yield`, and its body starts when first advanced. `yield from` delegates iteration to another iterable. Generator expressions create a lazy iterator. A list comprehension computes every result immediately. A generator instance is single-pass, so call its function again or save the values for a second traversal. [Python iterator types](https://docs.python.org/3.10/library/stdtypes.html#iterator-types), [Python yield expressions](https://docs.python.org/3.10/reference/expressions.html#yield-expressions)

A generator also supplies `send`, `throw` and `close`. Use `next` or `send(None)` to start it. `send(value)` resumes it with a value returned from its current yield expression. `throw` resumes by raising an exception at the yield, while `close` raises `GeneratorExit` inside it so cleanup can run. Returning from the generator ends iteration. Avoid manually leaking `StopIteration` from its body, because Python translates an unexpected escape into `RuntimeError`.

## C++ ranges, iterator strength and ownership

A range provides beginning and end positions, and the end may be a sentinel of a different type. Input iterators can be single-pass, forward iterators support multipass traversal, bidirectional iterators can also move backward, and random-access iterators support efficient offsets. Contiguous iterators additionally refer to consecutive storage. `std::ranges` algorithms require an appropriate category. Call `std::ranges::begin` and `std::ranges::end` when handling generic ranges.

Compose lazy `views::iota`, `filter`, `transform`, `take` and `drop` to avoid intermediate containers. Laziness changes when a predicate or transform executes. Keep side effects out unless evaluation order and possible repeated evaluations are acceptable. Views of containers often borrow their source, while some views own or generate it. Keep borrowed values alive and follow the container's invalidation rules. A ranges algorithm may return `std::ranges::dangling` when it cannot safely return a position from a temporary. [C++ range concepts](https://eel.is/c++draft/range.req), [C++ view adaptors](https://eel.is/c++draft/range.adaptors)

## Feature-tested materialization

A C++23 language mode alone does not guarantee every C++23 library feature is available. `<version>` exposes `__cpp_lib_ranges_to_container` for `std::ranges::to` and `__cpp_lib_ranges_zip` for `views::zip`. Feature-test the facility or use a portable alternative. In this example the fallback copies elements from the iterator by a loop and produces identical results. [C++ library feature-test macros](https://eel.is/c++draft/version.syn)

<!-- example -->

## Exercise and answer

You consume one Python value with `next(items)`, then call `list(items)`. Does the list include the first value? No, it starts at the iterator's current state. Restart from the original iterable if possible, or prepend the value yourself. In C++ copying an iterator does not guarantee independent traversal unless its category has a multipass guarantee.
