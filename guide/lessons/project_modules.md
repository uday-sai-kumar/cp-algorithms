## Program entry points

C++ starts a hosted executable at `main`. The program may consist of several **translation units**, usually one preprocessed source file per `.cpp`. The compiler analyzes and compiles each translation unit. The linker combines object files, resolves symbols such as calls to functions defined elsewhere, and produces an executable.

In Python, a module is a namespace holding the results of executing its module-level code. `import reports` finds and loads the module, then binds its name in the importer. Python normally caches the module object in `sys.modules` under its qualified name. Importing it again in the same process normally reuses that object. Files run as the entry point have `__name__ == "__main__"`. A main guard lets a file expose reusable functions without running its command-line workflow during import.

## Split a project cleanly

A C++ **declaration** supplies a name and type. A **definition** supplies the implementation or storage. Put public declarations in headers and ordinary function definitions in one implementation file. The preprocessor expands each `#include` before compilation.

```cpp
// report.hpp
#ifndef REPORT_HPP
#define REPORT_HPP
namespace report {
int double_score(int value);
}
#endif
```

```cpp
// report.cpp
#include "report.hpp"

int report::double_score(int value) {
    return 2 * value;
}
```

```cpp
// main.cpp
#include "report.hpp"
#include <iostream>

int main() {
    std::cout << report::double_score(3) << '\n';
}
```

```sh
c++ -std=c++23 main.cpp report.cpp -o report
./report
```

Include guards protect a header from repeated inclusion within a translation unit. The one-definition rule also applies across translation units. Multiple definitions of an ordinary externally linked function normally cause a duplicate symbol error. An `inline` header function and a template are allowed in multiple translation units under the rule's requirements, which is why template definitions usually live in headers. The `inline` specifier here permits the definition pattern. Actual inline expansion is an optimizer decision.

In Python, a regular package is a directory with `__init__.py`. The following layout separates reusable code from its command entry point.

```text
report/
    __init__.py
    scores.py
    __main__.py
```

```python
# scores.py
def double_score(value: int) -> int:
    return 2 * value
```

```python
# __main__.py
from .scores import double_score

print(double_score(3))
```

From the package's parent directory, run `python3 -m report`. The relative import resolves in package context. Running `python3 report/__main__.py` directly gives the file a different execution context. Namespace packages also exist and can span multiple locations. A regular package is a simpler starting point when you own the whole project.

## Names, visibility, and dependency direction

| Goal | C++23 | Python |
| --- | --- | --- |
| Group API names | `namespace report` and `report::total` | `import report` and `report.total` |
| Name implementation detail | Keep file-local helpers in an unnamed namespace in the implementation file | Prefix names such as `_validate` and document the public API |
| Reuse code | Include an interface and link the object or library that defines it | Import an installed package or a module on the import path |
| Own an entry point | Use one `main` for the executable | Use a main guard or a package `__main__.py` |
| Avoid cycles | Keep headers narrow and forward-declare when a complete type is unnecessary | Move shared definitions into a lower-level module both depend on |

For C++ build diagnostics, “not declared” means the compiler lacks the declaration or looked up a different name. An “undefined reference” usually means compile-time lookup succeeded and the linker lacks a matching definition. A “multiple definition” error usually points to ownership of a definition. When diagnosing Python, inspect `module.__file__` and `sys.path` to catch a local script shadowing a package. Circular imports can see partially initialized modules.

C++ named modules introduce interfaces with `export module` and consumers with `import`. The build system must compile interfaces in dependency order and supply the compiler's module artifacts. C++20 introduced named modules and C++23 standardized the standard-library module imports `std` and `std.compat`. Toolchain provisioning matters. The include-and-link workflow above remains an interoperable baseline. [C++23 working draft](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2023/n4950.pdf) · [Python import system](https://docs.python.org/3/reference/import.html)

## Preprocessing and conditional configuration

The C++ preprocessor handles directives such as `#include`, `#define`, `#if`, `#elif`, `#else`, and `#endif` before the compiler checks types. `#if` can select a sequence of tokens based on build flags or feature-test macros. Use typed constants and functions for ordinary code. A macro substitutes tokens, so `#define SQUARE(x) ((x) * (x))` evaluates an argument twice. Calling `SQUARE(i++)` introduces repeated side effects. A function template evaluates the argument once at the call boundary and has normal scope and type rules.

```cpp
#include <version>

#if defined(__cpp_lib_expected) && __cpp_lib_expected >= 202202L
#include <expected>
#endif
```

Conditional inclusion works before syntax analysis. C++ `if constexpr` instead selects a branch after parsing in contexts that support constant evaluation. In Python a normal `if` makes a runtime decision after the whole module parses. For an optional dependency, make the import explicit and keep the fallback narrow. Use `ModuleNotFoundError` carefully because a package may exist while an import inside that package fails. See [Modern versions](modern_versions.html) for choosing the right boundary.

<!-- example -->

## Practice

1. Move the example's aggregation into a separate reusable unit and run the same entry point again.
2. Explain why adding one more include guard would fail to fix an undefined reference to `report::total`.

**Answers.** For C++, put the declaration in a header, the definition in one `.cpp`, and link both translation units. For Python, put `total` in a module and import it into the entry point. A header guard controls preprocessing. The linker needs the definition with the correct signature, linkage, and namespace. See [Build, package, and reproduce a project](project_build.html).
