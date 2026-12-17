## Reuse behavior while keeping the interface

Inheritance works here because an urgent notice supports the same public operation as any other notice. A caller can use `render` without knowing the concrete kind of notice. The derived class extends a result by adding a prefix. When all you need is a selectable formatting rule, a containing object and an injected callable can be simpler than a subclass hierarchy. [Callable customization](generic_customization.html)

In C++, `virtual` enables dispatch through the base reference. `override` makes the compiler check that a derived function matches a virtual base signature. A missing trailing `const` in this example would otherwise declare a different member. The qualified call `Notice::render()` explicitly invokes the base implementation during the override. `final` on the class forbids further derivation. [C++ virtual functions](https://eel.is/c++draft/class.virtual)

In Python, normal method lookup on the object finds `UrgentNotice.render`. `super().render()` finds the next implementation in the actual class’s method resolution order and calls it with the same object. A derived class that needs no additional initialization can inherit `__init__`. If it defines its own initializer, it should call `super().__init__(...)` when the base state needs initialization. [Python super](https://docs.python.org/3.10/library/functions.html#super)

## Keep the whole object through the call

The C++ function takes `const Notice&` so it can refer to the original derived object. Replacing that parameter with a `Notice` value copies only the base subobject. This is slicing, and the copied concrete base then renders the ordinary message. Use an owning pointer when the caller transfers ownership or needs to store heterogeneous derived objects for later use. [Dispatch and composition](oop_polymorphism.html)

Python names refer to whole objects, so binding an urgent notice to a parameter annotated `Notice` preserves its concrete type. A different method signature can still break existing callers at runtime. Type checking and tests catch broken contracts.

<!-- example -->

## Exercises and solutions

1. Add `ArchivedNotice` with an `ARCHIVED ` prefix. Reuse the base renderer and keep its return type and parameter contract.
2. Predict the effect of adding a new overload named `render` in a C++ derived class. The new declaration can hide base overloads during lookup through the derived type. Use `using Notice::render;` if the base overload set should remain visible.
