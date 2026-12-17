## Pass behavior as data

A callback lets you change one operation without rebuilding the code that calls it. A wrapper can add behavior around a callable while preserving the callable’s job. The sample adds a per-wrapper invocation count to a multiplier. Key functions, validation policies, and event handlers use the same pattern.

The C++ factory takes a callable by value and moves it into its returned lambda. Each lambda expression has a closure type with fields for captures. The `mutable` specifier lets this closure increment its stored counter. `auto&&... args` accepts a pack of arguments. `std::forward<decltype(args)>(args)...` preserves their value categories for `std::invoke`. `decltype(auto)` preserves the called function’s return type, including references. Use reference captures only when the referent will outlive every call. [C++ lambda capture](https://eel.is/c++draft/expr.prim.lambda.capture)

In Python `@count_calls` means assignment of the wrapped function after the original definition is created. `nonlocal calls` lets the nested function update the enclosing counter. `functools.wraps` preserves metadata such as the name and makes the original function available as `__wrapped__`. `ParamSpec` relates the wrapper’s argument types and calling convention to the original callable during static checking. It is available in Python 3.10. [Python functools.wraps](https://docs.python.org/3.10/library/functools.html#functools.wraps) and [Python ParamSpec](https://docs.python.org/3.10/library/typing.html#typing.ParamSpec)

## Decide when state changes

This wrapper counts attempts and prints before calling the underlying function. If the callback raises an exception, the count still advances. Moving the update after a successful call would count completions. Choose the behavior the application needs and make the state’s lifetime clear.

A C++ template gives callers a concrete closure type and can avoid runtime indirection. `std::function` can store different copyable callable targets under one fixed signature. C++23 `std::move_only_function` supports move-only callable targets in implementations that provide it. Python stores the callable reference directly and calls it dynamically.

<!-- example -->

## Exercises and solutions

1. Wrap a second function using `count_calls`. Wrapping it again creates an independent counter in both languages, so its first use prints `call 1`.
2. Explain how to keep a callback alive beyond the scope where it is created. In C++, capture the needed values by value or use an appropriate owning object. Python closures keep their captured objects reachable for the closure’s lifetime.
