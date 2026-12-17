1. Entering the `try` block constructs the local `Session`. Its constructor prints `enter`.
2. `divide(12, 0)` checks the denominator before dividing and throws `std::invalid_argument("zero denominator")`.
3. Stack unwinding destroys the constructed session before the handler starts. The destructor prints `exit`.
4. The handler binds a const reference to the exception and uses `what()` to print `caught zero denominator`.
5. After the handler, execution resumes past the `try` statement and prints `continue`.

<!-- python -->

1. `with session()` enters the context manager created by `@contextmanager`. The generator prints `enter` and suspends at `yield`.
2. The call `divide(12, 0)` raises `ValueError("zero denominator")` before computing a quotient.
3. The context manager raises that exception at the suspended `yield`. The generator's `finally` block runs, printing `exit` before the exception reaches the outer handler.
4. The handler prints `caught zero denominator`. Execution then continues after the `try` statement and prints `continue`.
