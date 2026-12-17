## Separate language, implementation, and tooling

A language standard defines program semantics. A C++ toolchain includes a compiler, a linker, headers, an ABI and a standard library. Saying “C++23” selects the language mode. Library features depend on the library as well as the compiler. In Python, the interpreter runs your module and ships a standard library. A virtual environment controls which installed packages a project uses. It uses the interpreter with which it was created.

For small C++ examples, use one explicit command while learning the stages.

```sh
c++ -std=c++23 -Wall -Wextra -Wpedantic -g sample.cpp -o sample
./sample
```

Use `-g` to retain debug information and a release mode such as `-O2` for representative performance measurements. `-c` emits an object file without linking. For two object files, run the compiler driver with both object paths to link them. Include directories passed with `-I` solve header lookup. Linking an implementation library is a distinct operation.

## Grow into build targets

A **target** is an executable or library together with the sources and requirements needed to produce it. Put requirements on targets so consumers of a library can inherit its public include and language requirements.

```cmake
cmake_minimum_required(VERSION 3.20)
project(scores LANGUAGES CXX)

add_executable(scores main.cpp report.cpp)
target_compile_features(scores PRIVATE cxx_std_23)
set_target_properties(scores PROPERTIES CXX_EXTENSIONS OFF)
```

```sh
cmake -S . -B build
cmake --build build
```

The build directory stores generated files and cache entries separately from source. A clean directory helps when switching compilers or generators. Choose public headers deliberately when producing a library. Keep the compiler, standard-library choice, target architecture, and build options compatible across objects that share a binary interface. A C++ class layout or mangled function name can differ when those settings differ.

Feature macros are useful for optional C++23 facilities. Include `<version>` and check the feature's own macro, for example `__cpp_lib_expected`, before compiling an implementation that requires it. A complete language mode still benefits from a call-site or compile probe for the precise operation you need. [CMake compile features](https://cmake.org/cmake/help/latest/command/target_compile_features.html) · [C++ library feature-test macros](https://en.cppreference.com/cpp/utility/feature_test.html)

## Create a Python project environment

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip --version
python -m pip install -e .
```

Use the selected interpreter's `-m pip` so package installation follows the same interpreter that runs the program. An editable install makes local source edits visible without a full reinstall in typical development layouts. A wheel is a built distribution. A source distribution contains build inputs. Pure Python wheels can often be portable, while a native extension wheel has tags for interpreter, ABI, and platform compatibility.

A minimal package build configuration can keep project metadata and requirements together.

```toml
[build-system]
requires = ["setuptools>=68"]
build-backend = "setuptools.build_meta"

[project]
name = "scores-example"
version = "0.1.0"
requires-python = ">=3.10"
dependencies = []
```

For an application, record a repeatable dependency resolution and test it in a new environment. For a reusable library, publish compatible version ranges and test supported interpreter versions. Keep generated cache directories, build outputs, and virtual environments out of source commits. The source package name imported by Python can differ from the distribution name installed by pip. [Python packaging guide](https://packaging.python.org/en/latest/tutorials/packaging-projects/) · [Virtual environments](https://docs.python.org/3/library/venv.html)

## Diagnose failures by stage

| Symptom | First inspection |
| --- | --- |
| C++ declaration missing or template constraints rejected | Check the header, namespace, compiler mode, and first diagnostic near your code |
| C++ undefined reference | Check the object files and libraries passed to the linker and verify the matching signature |
| Runtime shared library fails to load | Check the installed library, architecture and loader configuration |
| Python import fails only in a new shell | Print `sys.executable` and check the package installed with that interpreter |
| Same dependency names, different behavior | Record actual versions and reproduce in a clean environment |
| Code works locally but not on a judge | Match language mode, available standard library, entry point, input contract, and resource limits |

<!-- example -->

## Practice

1. A C++ header compiles, but the final executable reports that `double_score` is undefined. Which stage failed?
2. Your editor imports a Python package while `python -m` in a new shell cannot. What would you compare?

**Answers.** The linker could not find a compatible definition, so inspect the sources and libraries on that target. For Python, compare `sys.executable` and package installation paths, then activate or explicitly invoke the intended environment.
