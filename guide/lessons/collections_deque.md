## Work from both ends

`append` and `appendleft` push to opposite ends, while `pop` and `popleft` return the removed item and raise `IndexError` on emptiness. `extend` appends in input order. `extendleft` repeatedly places the newest input at the left, so the resulting batch order is reversed. `rotate(n)` shifts right for positive `n` and left for negative `n`, with the contents viewed cyclically. `reverse` reverses in place. Both end appends and pops are approximately `O(1)` operations. [Python deque](https://docs.python.org/3.10/library/collections.html#collections.deque)

## Bounded behavior and indexing

The read-only `maxlen` is `None` for an unbounded deque. Bounded appends and extensions discard entries at the other end when needed. A full deque's `insert(i, x)` raises `IndexError`. A bound of zero accepts appends but retains no items. `remove(x)` erases the first equal value and raises `ValueError` if absent. `index(x, start, stop)` finds a matching position, optionally in a subrange, and `count(x)` counts matches. These searches may traverse the whole deque. Indexing is efficient at the ends and costs `O(n)` near the middle. Slicing is unsupported directly.

`clear` empties it, `copy` makes a shallow copy, and `len`, membership, ordinary iteration and `reversed` are available. Deques also support concatenation and repetition with their sequence operators. End append and pop operations are thread-safe individually, while a compound check-then-pop requires coordination.

A C++ `std::deque` supports constant-time indexed access and uses `push_front`, `push_back`, `pop_front`, `pop_back`, `front` and `back`. It lacks a built-in maximum length. Enforce an application bound by popping the opposite end before or after insertion. Appending at either end can invalidate iterators even when references to existing elements are preserved. [C++ deque modifiers](https://eel.is/c++draft/deque.modifiers)

<!-- example -->

## Exercise and answer

You have `deque(maxlen=3)` and need to preserve the input order `a, b` when prepending a batch. Call `d.extendleft(reversed(['a', 'b']))`. For a general one-shot iterator, materialize its batch first when the original input order must be preserved.
