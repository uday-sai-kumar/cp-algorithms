## Scope controls which name you find

A name's **scope** is the region where it can be used. An inner scope can declare a name with the same spelling as an outer one, **shadowing** it. In C++, a declaration inside a block is visible from that declaration until the block ends. A local object typically also ends its lifetime there. Returning a reference to a local vector would leave the caller with a reference to an object that has already been destroyed. Returning the vector by value transfers a usable result to the caller.

In Python, assignments in a function normally create local bindings. An `if` or `for` within that function does not create a separate local scope. A nested function can read names from its enclosing function. A `nonlocal` declaration lets it rebind an existing variable in that enclosing scope. Use clear names for inner state and prefer function parameters to far-away global variables. [Python execution model](https://docs.python.org/3.10/reference/executionmodel.html#binding-of-names).

## Identity and equality answer different questions

Two objects can hold equal values while remaining independent. The examples create a list or vector and a separate copy with the same elements. Python's `==` compares those elements, and `is` tests whether two names refer to the same object. In C++, the example tests whether two references denote the same vector by comparing addresses. A mutation through an alias is visible through every name for the same object. The separate copy retains its earlier value. [Python objects, values, and types](https://docs.python.org/3.10/reference/datamodel.html#objects-values-and-types).

Do not use identity to compare ordinary Python string or integer values. Internally reused objects can make identity look like equality in some small examples. The code still needs value equality. Use identity checks for a known singleton such as `None` or when aliasing itself matters.

<!-- example -->

## Give each closure its own state

A **closure** is a callable with access to captured state. Each call to `make_counter` creates a fresh count and returns a callable that advances it. C++ captures the count inside the lambda by value. The `mutable` specifier permits updates to that stored copy. Python's inner function uses `nonlocal` to update the enclosing binding. The result `1 2 1` shows a counter advancing twice while another begins at one.

## Exercises and solutions

1. Replace the independent copy with a second alias. What is the `after edit` result?
   **Solution.** Both readings become 8 because both refer to the same edited container.
2. Create three counters and call only the third twice. What will the other two return on their first calls?
   **Solution.** Each returns 1. Calling the third did not change their separate state.
