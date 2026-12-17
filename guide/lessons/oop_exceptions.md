## Put cleanup beside acquisition

When an operation fails, recover at a boundary that has enough context to handle the exception. The sample divides nonnegative integers with a positive denominator, so both languages produce the same quotient. The zero-denominator call fails, the session closes, and then the handler prints a message and continues. The cleanup belongs to the session boundary.

In C++, fully constructed automatic objects are destroyed in reverse construction order as execution unwinds toward the matching handler. If a constructor fails, the completed members and bases are destroyed. The destructor for the incomplete object itself is skipped. Catch exceptions such as `std::invalid_argument` by const reference. A bare `throw;` within a handler preserves the current exception, including its dynamic type. Cleanup should avoid throwing, especially while another exception is already being unwound. [C++ stack unwinding](https://eel.is/c++draft/except.ctor)

In Python a context manager supplies `__enter__` and `__exit__`. The result of `__enter__` can be bound by `as`. The exit method receives exception information on the exceptional path. Returning a truthy value suppresses the exception. `@contextmanager` adapts a generator with one `yield` into this interface. Putting cleanup in `finally` ensures it runs on both paths. [Python contextlib](https://docs.python.org/3.10/library/contextlib.html#contextlib.contextmanager)

## Design failure paths on purpose

Prefer specific handlers. An exception caught broadly at a reporting boundary can gain useful context, but swallowing it may leave invalid state unnoticed. Python `raise NewError(...) from exc` retains the cause. If several context managers are acquired dynamically, `contextlib.ExitStack` can unwind them in reverse order.

For an operation that mutates state, check input first and decide what a caller may observe after a failure. An operation with the strong exception guarantee leaves its observable state as it was before the failed change. A common pattern is to build a replacement using locals, then publish it with a commit step that cannot fail. Use [explicit result values](generic_results.html) for expected failures that callers frequently branch on.

<!-- example -->

## Exercises and solutions

1. Replace the zero denominator with 3 and print the result inside the scope. The output now contains `enter`, `4`, `exit`, and `continue` with no caught error.
2. Add a second session after the first and assign each a different label. The second session exits first, which you can verify with nested Python `with` blocks or local C++ declarations.
