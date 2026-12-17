## Ask for the required operation

A formatter only needs an object that supplies `label()`. A parcel and an invoice have that operation without sharing a base class. This is a structural interface. Expressing only the capabilities the formatter needs makes it easier to add unrelated implementations.

The C++ concept `Labelled` names a requirement. `requires(const T& item)` checks expressions involving an imagined const object and does not execute them. The compound requirement `{ item.label() } -> std::same_as<std::string>;` checks that the call is well formed and that the result type is exactly `std::string`. `const Labelled auto&` abbreviates a constrained template parameter. An alternative spelling is `template<Labelled T> std::string describe(const T& item)`. [C++ template constraints](https://eel.is/c++draft/temp.constr)

Python’s `Protocol` describes the same operation for a type checker. A class need not inherit from `Labelled` to qualify. The function body runs `item.label()` normally. Handing it an integer gives a runtime failure if execution reaches that attribute access. `@runtime_checkable` can make a protocol eligible for selected `isinstance` checks, but that runtime check does not validate method signatures or result types. [Python Protocol](https://docs.python.org/3.10/library/typing.html#typing.Protocol)

## State behavior as well as shape

A compiler or checker can verify that a label operation exists. It cannot infer that the string is nonempty or suitable for the user’s locale. Document behavioral expectations and test them. Use a more permissive C++ `std::convertible_to` requirement when the implementation deliberately accepts convertible results and performs the needed conversion. Make the requirement match the body.

Compare this chapter with [runtime dispatch through inheritance](oop_polymorphism.html). A C++ template checks capabilities at compilation and can generate a distinct implementation for each concrete type. Runtime polymorphism offers a common type for heterogeneous values behind the interface. A Python protocol describes shared capabilities even though method dispatch stays dynamic.

## Read the older template idioms

In C++ discussions, **SFINAE** stands for substitution failure is not an error. If substitution makes the immediate context of a candidate template ill formed, the candidate can be removed from overload resolution. An error triggered by instantiating its function body remains a compile error. Older code often places the requirement in `std::enable_if_t` or a `decltype` return type.

```cpp
#include <string>

template<class T>
auto legacy_label(const T& item) -> decltype(std::string(item.label())) {
    return std::string(item.label());
}
```

This return type is well formed when `item.label()` can initialize a `std::string`. For new code, a named concept can express that requirement and explain a rejection at the call site. Use `if constexpr` to choose an implementation inside an already selected candidate. For example, `if constexpr (std::is_integral_v<T>)` can pick an integer path in a function template. It serves a different phase from an overload constraint.

<!-- example -->

## Exercises and solutions

1. Implement a third type whose label is `pallet`. Add `label() const` returning `std::string` in C++, or `label(self) -> str` in Python. No base class or formatter edit is needed.
2. What if the C++ method returns `std::string_view`? The current exact type constraint rejects it. You can redesign the interface around `std::string_view` with an explicit conversion into the constructed output. A returned view still requires valid underlying storage.
