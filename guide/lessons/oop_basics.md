## The object and its invariant

A stock counter has a state (its units), an invariant (units are always nonnegative), and operations that preserve the invariant. Creating the object with a negative count fails. A request for more units than remain is a normal outcome, so `take` returns false and preserves the count. A negative request violates the operation’s contract, so it raises an exception. Decide and document which failures are ordinary outcomes when you design an interface.

In C++, the member initializer `units_(units)` runs before the constructor body. The `explicit` constructor allows deliberate construction such as `Stock{8}` and blocks implicit conversion from an integer in a call that expects a `Stock`. `units() const` can be called on a const object. A private member is accessible to the class and its friends.

In Python, the class call normally creates an instance through `__new__` and initializes it through `__init__`. Constructors for most ordinary classes only need to implement `__init__`, which returns `None`. `_units` marks internal state by convention. The read-only `units` property lets callers read it through `stock.units` without exposing a public setter. [Python data model](https://docs.python.org/3.10/reference/datamodel.html#basic-customization)

## Copies, aliases, and mutation

`Stock snapshot = original` in C++ uses the copy constructor. The compiler-generated copy copies this class’s integer. `Stock& shared = original` binds a reference to the original, so calling `shared.take(3)` changes the original. A C++ reference must be initialized and stays bound to its referent.

`shared = original` in Python binds another name to the same object. `copy(original)` asks for a shallow copy. This is sufficient because the stock’s single stored integer is immutable. If you add a mutable list of withdrawals, a shallow copy normally leaves both objects referring to that same list. Choose the desired copying policy as part of the class design. See [ownership and borrowing](oop_ownership.html) for resource handles and [data attributes](oop_attributes.html) for validating fields.

<!-- example -->

## Trace the state

Both objects start with eight units. The alias’s request lowers the original to five. The snapshot’s separate request lowers its count to seven. The six-unit request is then declined and leaves the original at five.

## Exercises and solutions

1. Add a cheap check for whether five units are available without modifying the stock. Compare the request with `units()` or `units` and check that the request is nonnegative. A `can_take` method can give that rule a named home.
2. Add a history list. For Python, copy the history explicitly when creating a snapshot if histories should be independent. For C++, using a `std::vector<int>` member gives independent vector storage under ordinary copying.
