## Two mechanisms that solve different problems

Python computes a method resolution order (MRO) for every class using C3 linearization. It keeps declared local base order where possible and preserves each base’s existing order. `super()` means the next implementation along that order for the actual instance. Inspect `Job.__mro__` in the sample to find `Job`, `Logged`, `Checked`, `Common`, and `object`. [Python super](https://docs.python.org/3.10/library/functions.html#super)

Each Python initializer in the chain should consume the arguments it needs and pass the remaining arguments onward. Here `Logged` and `Checked` forward `start` unchanged. Both append their text after `super().__init__` returns. `Common` initializes the text first, then `Checked` appends, then `Logged` appends. Calling `Common.__init__` directly in each mixin would reinitialize shared state and bypass cooperative steps.

C++ multiple inheritance builds base subobjects. If `Checked` and `Logged` inherit `Common` without `virtual`, `Job` contains two separate `Common` subobjects. Access through `job.text` would be ambiguous. With both paths virtual, there is one shared `Common` subobject. The most-derived class initializes that virtual base, before its direct bases. The `Common(...)` initializers inside `Checked` and `Logged` apply when those classes are constructed as complete objects. [C++ multiple bases](https://eel.is/c++draft/class.mi) and [base initialization](https://eel.is/c++draft/class.base.init)

## Keep responsibility distinct

The C++ constructor explicitly picks the operation order by calling `check` then `log`. Unrelated bases that declare the same member name can still make lookup ambiguous, even with virtual inheritance. Qualified calls or a derived override can resolve the intended operation. A virtual function with two competing final overriders in a shared virtual base needs a unique final overrider in the derived class.

Use mixins for independent capabilities whose ordering rules are visible. Composition is often easier to extend when the mixins need shared mutable state or frequent coordination.

<!-- example -->

## Exercises and solutions

1. Predict the Python text after changing the bases to `class Job(Checked, Logged)`. Initialization reaches `Common` through the new order and returns outward, so the result is `job+log+check`.
2. Why do `Checked()` and `Logged()` initialize `Common` in C++? Each of them may be a most-derived object when constructed directly, and `Common` requires a start string.
