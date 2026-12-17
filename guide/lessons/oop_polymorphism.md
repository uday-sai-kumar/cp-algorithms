## Separate the policy from the owner

Checkout knows how to produce a quote by calling a pricing policy. Each rate knows its own pricing rule. The dependency is supplied at construction, so the decision about which rate to use stays outside checkout. Composition keeps the role of checkout distinct from the role of a rate. Adding another rate usually requires a new implementation and a new place to select it.

In C++, a pure virtual function is declared with `= 0`. It makes the base abstract so callers cannot create a plain `Rate`. `Checkout` takes a `std::unique_ptr<const Rate>` by value and moves it into its own member, transferring ownership. Deleting derived rates through that pointer uses the base’s virtual destructor. The const interface permits reads through the pointer and leaves the rate available for repeated quotes. [C++ virtual functions](https://eel.is/c++draft/class.virtual)

In Python, `ABC` and `@abstractmethod` prevent ordinary instantiation of the abstract base and its incomplete subclasses. A `Rate` annotation also documents what the caller supplies, with enforcement by static tooling when used. The assignment `self._rate = rate` retains a reference to the rate. Other objects can still retain references to that instance. [Python abc](https://docs.python.org/3.10/library/abc.html)

## Choose dispatch at the right time

Both examples use runtime dispatch because different calls can choose different implementations. C++ templates and Python protocols can express other useful styles for this interface. A C++ concept checks a requirement when a template is compiled. A Python protocol lets an unrelated object qualify structurally during type checking. See [concepts and protocols](generic_constraints.html) for those forms. For a single short operation, consider a function as the interface. [Callable customization](generic_customization.html)

The demo documents a nonnegative unit count. C++ uses an unsigned 32-bit count and widens before multiplying. Callers should validate signed input before converting to unsigned. Python checks for negative counts at checkout.

<!-- example -->

## Exercises and solutions

1. Add a rate that charges two per unit plus a base fee of five. Override `charge` to return `2 * units + 5`, widening the multiplication in C++ as in the sample. Five units produce 15.
2. Write a test for the forwarding behavior of checkout. Inject a rate that returns the unit count itself and check that a quote for seven returns seven.
