## Validate through the public operation

A progress report contains two percentages. Storing a plain public integer allows values above 100. The C++ `Percentage` type owns its value and validates construction and every write. Python’s descriptor supplies the same validation each time a bound attribute is assigned. The values still belong to the individual progress instance.

Use a Python property when validation is specific to one attribute. Define a getter with `@property` and attach a setter with `@name.setter`. A descriptor is useful when several attributes need the same behavior. `Percentage.__set_name__` records the field’s private storage name when Python creates the class. Each field needs its own descriptor instance so that the two names remain distinct. [Python descriptor guide](https://docs.python.org/3/howto/descriptor.html)

## Follow the attribute lookup

`progress.verified = 55` invokes `Percentage.__set__`, which validates and stores `55` under the backing name. `progress.verified` invokes `__get__` on the descriptor. When class access has no instance, `Progress.verified` returns the descriptor itself in the sample. This makes introspection possible and avoids trying to read a value from `None`.

Data descriptors define `__set__` or `__delete__` and take precedence over instance dictionary entries of the same name. Non-data descriptors, including ordinary bound-method descriptors, can be shadowed by an instance attribute. A property is a data descriptor. Writing the backing name directly bypasses the public validation convention, so keep those names internal. [Python descriptor invocation](https://docs.python.org/3.10/reference/datamodel.html#invoking-descriptors)

In C++, reusable value types work well when every value carries this invariant. For a relationship between multiple fields, such as verified progress never exceeding downloaded progress, put the validation in the aggregate’s own operation. Validate both fields before committing an update.

## Class creation hooks and metaclasses

A Python class is itself an object. Its metaclass, normally `type`, creates it from the class name, bases, and executed class namespace. During normal class construction `type.__new__` calls descriptor `__set_name__` and the superclass's `__init_subclass__` hook. Class decorators receive the resulting class afterward. Use a class decorator for a local transformation, `__init_subclass__` for policies inherited by subclasses, and a metaclass when the framework needs to control class creation itself.

```python
class Tagged(type):
    def __new__(mcls, name, bases, namespace):
        namespace.setdefault("tag", name.lower())
        return super().__new__(mcls, name, bases, namespace)

class Invoice(metaclass=Tagged):
    pass

assert Invoice.tag == "invoice"
```

Metaclasses can interact when combining base classes. An applicable metaclass needs to be compatible with the metaclasses of all bases. Prefer a simple hook when it provides the same behavior. C++ class templates, traits, and concepts handle many analogous customization tasks through compilation. Python's class creation hooks execute when the class definition runs. [Python class creation data model](https://docs.python.org/3/reference/datamodel.html#customizing-class-creation)

<!-- example -->

## Exercises and solutions

1. Give a report progress of 5 and 20, then try assigning a verified value of -1. Both demo designs reject the update before storing, keeping 20 available for later validation.
2. How should the model enforce `verified <= downloaded`? Give `Progress` a validated operation for updating both values and route all writes through that operation. Field-level range checks can stay in the existing value type or descriptor.
