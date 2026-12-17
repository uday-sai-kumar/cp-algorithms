## From source to a running program

A source file is text that describes a program. The C++ compiler checks it, translates it, and links it with the code needed to start the program and use the standard library. The result is an executable. The Python command starts an interpreter and asks it to execute the file. Both programs in this lesson write one line to standard output.

The C++ entry point is `main`. Reaching the end of `main` is equivalent to returning zero, the usual exit status for success. In Python, top-level statements run when a file is executed or imported. The `if __name__ == "__main__":` guard runs `main()` when this file is the program entry point. Importing the file still defines the function, which is useful when testing or reusing it.

## Select the tools explicitly

Open a terminal in the repository root. The commands below use the conventional `c++` and `python3` names. If your compiler is installed as `g++` or `clang++`, use that name in the same command. Check which version you invoke, since two installations on one machine can provide different commands.

```sh
c++ --version
python3 --version
c++ -std=c++23 -Wall -Wextra -pedantic -O2 guide/cpp/setup.cpp -o setup-example
./setup-example
python3 guide/python/setup.py
```

Pass `-std=c++23` even if the compiler accepts the source without it. Both the compiler and its standard library affect which C++23 features are available. Check the judge's documented compiler and language options before relying on a feature. This guide's Python source uses Python 3.10 as its minimum syntax and library version. Select an explicit Python 3 option when submitting to a judge, then check its listed interpreter version. [GCC language mode options](https://gcc.gnu.org/onlinedocs/gcc/C-Dialect-Options.html), [Python command-line reference](https://docs.python.org/3.10/using/cmdline.html).

<!-- example -->

## Diagnose the first failure

Compiler errors usually include the file and line where parsing or type checking failed. Read the first error and recompile after the fix, since a missing brace can cause errors far below it. A linker error happens later and often means a declared function was used without a matching definition. Python reports a syntax error before the file can run or prints a traceback describing the calls that led to a runtime error. A correct program can still give a wrong answer if its output contains extra prompts or labels. The next I/O chapter shows how to compare exact output with a judge sample. [Contest input and output](io.html).

## Exercises and solutions

1. Change the message to `hello` in both programs. Run both and compare each output line.
   **Solution.** Change the string literal in each source, recompile the C++ file, and rerun both. If the C++ output still says `ready`, check the compile exit status and the executable path.
2. Explain why importing the Python file can expose `main` without printing a line.
   **Solution.** The function definition binds the name `main`. The guard is false under an ordinary import, so the call inside it is skipped.
