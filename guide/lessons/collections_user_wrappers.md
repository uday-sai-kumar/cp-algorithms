## Understand the wrapper classes

`UserDict`, `UserList` and `UserString` are designed for customization through ordinary Python class methods. Their public `.data` attribute holds a real `dict`, `list` or `str`, respectively. `UserDict` initializes as a new dictionary from a mapping or key-value pairs, with optional keyword items. `UserList` initializes from an optional iterable and makes a fresh list. Both copies are shallow. `UserString` uses the supplied string or its string conversion. Methods returning a new wrapper can call the subclass constructor, so additional required initialization fields need special handling. [Python UserDict, UserList and UserString](https://docs.python.org/3.10/library/collections.html#collections.UserDict)

## Preserve the collection interface deliberately

`UserDict` follows the mutable mapping protocol with key lookup, assignment, deletion, iteration and size. Methods such as `update`, `setdefault`, `pop`, `items`, `get` and `copy` let the class serve as an ordinary mapping. `UserList` supports sequence access, including slices, as well as `append`, `extend`, `insert`, `pop`, `remove`, `sort`, `reverse`, `copy`, concatenation and repetition. `UserString` exposes familiar immutable string operations such as indexing and slices, `replace`, case conversion, `strip`, `split`, `find`, `join` and formatting. A transformation generally returns a value without changing the original string. Some methods return plain values, such as an index, boolean, list of strings or the result of `str()`.

The wrappers retain the usual time costs of the corresponding underlying operations, plus forwarding or policy overhead. Direct access to `.data` can bypass policy checks. If a class needs strict control over mutations, prefer an owned private container and expose only the allowed operations. In C++, wrapping `std::map`, `std::vector` or `std::string` by composition similarly avoids promising behaviors the class cannot safely support. [Python collection protocols](https://docs.python.org/3.10/library/collections.abc.html)

<!-- example -->

## Exercise and answer

A `UserDict` subclass overrides assignment to reject negative scores. Can someone bypass it by writing `scores.data['sam'] = -1`? Yes. Validate all public insertion paths, and use encapsulated storage when the caller must be prevented from editing the underlying container directly.
