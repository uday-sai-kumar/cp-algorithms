## Preserve a type relationship

A generic function describes a pattern once. This sample takes one value and a count, then returns a list whose elements have the original type. The interface preserves whether the elements are integers or strings, so callers can use the result without casting.

In C++, `template<class T>` introduces a type parameter. A call with `7` lets the compiler deduce `T = int` and instantiate the function. `repeat_value<std::string>("go", 2)` supplies a template argument explicitly and allows the appropriate conversion. The function sees `const T&` so it does not copy its parameter just to receive it. Building `std::vector<T>(count, value)` then copies `value` into each slot. A move-only element cannot be filled this way. To create a fresh instance for each position, use a factory callable. [C++ template deduction](https://eel.is/c++draft/temp.deduct)

In Python, `T = TypeVar("T")` and the repeated annotation `value: T -> list[T]` connect types for static analysis. Python runs one function body regardless of the element type. Its list multiplication repeats references, so several elements refer to the same mutable object if the value is mutable. The demo uses immutable inputs and produces equivalent visible results. [Python TypeVar](https://docs.python.org/3.10/library/typing.html#typing.TypeVar)

## Deduction and arguments matter

A same-type C++ template such as `template<class T> T choose(T a, T b)` cannot deduce one `T` from `1` and `2.5`. Provide an explicit agreed type or redesign the constraints around conversions. Return types generally do not drive deduction for ordinary function calls. Python checkers may infer a common type for differently typed arguments, depending on the annotation and context.

Both versions take O(count) time and storage for fixed-cost element operations. Copying large C++ values can increase the actual cost. The C++ count parameter must be a valid allocation size. Validate signed external input before converting it to `std::size_t`. The Python version rejects negative counts explicitly.

<!-- example -->

## Exercises and solutions

1. What is the result of `repeat_value([], 3)` in Python? You get a list containing three references to the same empty list. Build a new list at each step with `[[] for _ in range(3)]` to give the elements independent state.
2. Generalize the operation to invoke a factory three times. C++ can fill a vector with `push_back(factory())` in a loop. Python can return `[factory() for _ in range(count)]`.
