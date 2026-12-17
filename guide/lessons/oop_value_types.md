## Design value equality before operators

A point represents two coordinates. Two different point objects with the same coordinates compare equal because their values are equivalent. The addition operator builds a new point from coordinate sums. This example compares the x-coordinate before the y-coordinate. Coordinate sums in the C++ sample must fit in `int`. A wider type or checked arithmetic can help when inputs may be large.

In C++, a defaulted `operator<=>` compares bases and members in their declared order. With this declaration, the compiler also implicitly declares a defaulted equality operator because the class has no explicit `operator==`. Relational expressions such as `p < q` can use the three-way comparison. The non-member `operator+` handles two point operands, and the stream operator returns the stream reference so output calls can chain. [C++ defaulted comparisons](https://eel.is/c++draft/class.compare.default)

In Python, `@dataclass(frozen=True, order=True)` generates an initializer, a debugging representation, equality, and ordering methods. Ordering compares fields in declaration order and expects the same concrete dataclass type. Frozen dataclasses block ordinary field reassignment. Mutable objects stored as fields can still change unless you choose immutable field values. [Python dataclasses](https://docs.python.org/3.10/library/dataclasses.html)

Use `__post_init__` for validation after a generated initializer assigns the fields. Mark shared metadata with `ClassVar` when it should stay out of generated methods. A mutable per-instance field can use `tags: list[str] = field(default_factory=list)`, which creates a fresh list during each construction. Dataclasses do not validate annotated types by themselves.

## Protocols behind operators and built-ins

`print(point)` calls `str(point)`, which can use `__str__` for presentation. `repr(point)` provides a debugging representation. Python addition looks up `__add__` on the operand type. Returning `NotImplemented` for an unsupported operand lets Python try the reflected operation where applicable, then raise `TypeError` if neither operand handles it. It differs from throwing `NotImplementedError`. `len(x)` uses `__len__`. Implement that method when an object genuinely models a sized collection. [Python special methods](https://docs.python.org/3.10/reference/datamodel.html#special-method-names)

Hashing must respect equality. If equal keys compare by their coordinates, a matching hash function must give them equal hashes. Use values that stay stable while the objects are keys.

<!-- example -->

## Exercises and solutions

1. What happens if `y` is declared before `x`? Default initialization order and generated comparisons follow field order in these examples. To keep ordering by x explicit, implement the comparison around `(x, y)`.
2. Add a mutable list to each Python instance of a different dataclass. Use `field(default_factory=list)` to create a fresh list for each instance.
