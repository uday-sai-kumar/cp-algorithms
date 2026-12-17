1. Define `mode()` with two paths selected by C++23 `if consteval`. The return type is a view over the selected string literal.
2. Evaluate `constexpr auto built = mode()` as a constant expression. The constant-evaluation branch returns `"compile"`, and the `static_assert` checks that result.
3. Running `main` streams the stored view in `built`, producing `mode=compile`.
4. The call to `mode()` inside the second stream expression is an ordinary runtime use. It selects the other branch and produces `mode=runtime`. An optimizer can still simplify the call while preserving this result.

<!-- python -->

1. When the script runs directly, iterate over the tuple `("compile", "runtime")`. These are values passed to the function.
2. For the first call, `stage = "compile"`. The literal alternative `"compile" | "runtime"` matches, and the f-string returns `"mode=compile"` to the caller.
3. The second call passes `"runtime"`. The same pattern accepts the other alternative, returning `"mode=runtime"`. The loop prints both returned strings in tuple order.
4. An unexpected stage would reach `case _` and raise `ValueError`. The two labels in this demo illustrate pattern matching at runtime.
