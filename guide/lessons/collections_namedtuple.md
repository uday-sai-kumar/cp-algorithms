## Define and construct a record

`namedtuple('Result', ['name', 'score'], defaults=[0])` creates a tuple subclass. Supply field names as a sequence or as whitespace- or comma-separated text. Names normally must be unique valid identifiers that neither start with an underscore nor match a Python keyword. `rename=True` substitutes invalid or repeated names with generated positional names. `defaults` covers the rightmost fields. Pass `module` explicitly if the generated type needs a particular module name. For pickle support, bind the generated class at module scope under its type name. [Python namedtuple](https://docs.python.org/3.10/library/collections.html#collections.namedtuple)

## Read and transform

Indexing, slicing, unpacking, `len`, inherited `count` and `index`, and field attribute access follow tuple behavior. `_fields` exposes field names and `_field_defaults` exposes only fields with defaults. `Type._make(iterable)` constructs from the exact number of fields. `record._replace(score=11)` returns a new record. `record._asdict()` builds a regular dictionary in field order. Fields cannot be assigned, though a mutable object stored in a field can still change. Hashing requires all fields to be hashable. Tuple-style equality compares the values in order, even across distinct tuple subclasses.

Use `typing.NamedTuple` for the class syntax and type annotations. A subclass of a generated tuple can add behavior, for example a computed property. Declare `__slots__ = ()` to keep the base record's compact storage. When a record needs richer mutable state or class-sensitive equality, use a suitable dataclass. C++ `struct` gives named members and can support structured bindings, `std::tuple` gives positional access, and neither imposes Python's tuple immutability. [Python typing.NamedTuple](https://docs.python.org/3.10/library/typing.html#typing.NamedTuple)

<!-- example -->

## Exercise and answer

Define `Point = namedtuple('Point', 'x y', defaults=[0])`. What are `Point(4)` and `Point(4)._replace(y=7)`? They are `Point(x=4, y=0)` and `Point(x=4, y=7)`. The replacement preserves the original object. A separate one-field `defaults=[0]` applies to `y` because it is the rightmost field.
