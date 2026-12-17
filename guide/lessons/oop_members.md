## Give each piece of state one owner

A ticket contains a label and price for that instance. The shared currency belongs to the class. Ask what should change when you modify one object. A ticket discount touches only that ticket, while every ticket in this model reports the same currency.

In C++, a non-static member function receives its object through `this`. Const member functions, such as `price() const`, offer read access through a const instance. A static member function has no `this`. `Ticket::standard("Local")` is a named constructor that goes through the same validation as regular construction. `static constexpr` stores a class-wide constant. Initialize C++ data members in the order they are declared, which is also the order the language uses. [C++ initialization order](https://eel.is/c++draft/class.base.init)

In Python, `local.apply_discount(3)` binds `local` to the first parameter `self`. A `@classmethod` receives the calling class, so `Subclass.standard(...)` passes `Subclass` as `cls` and constructs that subclass if its constructor accepts the arguments. A `@staticmethod` gets exactly the parameters the caller supplies. The validation helper is static because it needs only the proposed discount and the price. [Python method binding](https://docs.python.org/3.10/reference/datamodel.html#instance-methods)

## Choose the construction boundary

Check invariants during construction and before updates. This example verifies the incoming discount before subtracting. In C++, `int amount` restricts the operation to integer inputs after argument conversions. The Python annotation tells a type checker about that contract. If the class accepts untrusted, untyped callers, validate the value types and bounds explicitly.

A Python mutable class attribute, such as `history = []`, is shared when every instance looks up the same list. Write `self.history = []` in `__init__` to give each ticket its own history. Assigning `local.currency = "EUR"` creates an instance attribute in this demo, so choose a clear API for class-wide defaults.

<!-- example -->

## Exercises and solutions

1. Add a premium factory with a price of 35. Call the ordinary constructor inside a C++ static factory and use `cls(label, 35)` in a Python class method.
2. Predict the result if the express ticket receives a discount of 25. Both implementations reject the operation before changing its price, which remains 24.
