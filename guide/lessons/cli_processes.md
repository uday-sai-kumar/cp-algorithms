## Design command-line input and output

A shell typically tokenizes command-line text before the program receives arguments. A value containing spaces should arrive as one argument if it was quoted correctly in the shell. C++ receives arguments through `int argc, char* argv[]`. Python exposes the list through `sys.argv` and offers `argparse` for structured flags, help, defaults, and validation.

| Channel | Purpose |
| --- | --- |
| Arguments | Small configuration such as `--limit 3` and input paths |
| Standard input | Piped or redirected data or interactive responses |
| Standard output | Program results intended for people or another program |
| Standard error | Diagnostics and logs that should stay separate from results |
| Exit status | Success or the program's documented failure category |

The runnable examples print the default limit when invoked with no arguments. Try `--limit 0`, which should succeed, and `--limit -1`, which should fail. C++ checks that `from_chars` consumed the whole token and that no signed range error occurred. Python's parser checks the integer syntax and your program then checks the allowed range. Document these decisions where users can see them in help text. A production CLI should define what `--` means and how flags that appear more than once are interpreted.

## Environment and processes

An environment variable is inherited configuration available to the process. Python exposes a mapping through `os.environ`. A C++ application can use `std::getenv` from `<cstdlib>`. A missing value gives a null pointer. Treat environment values as strings from outside the program. Validate numeric fields, choose a default for missing values, and keep credentials out of logs.

A process has its own address space and generally inherits selected environment and stream handles. A child process can be launched with arguments, and its parent can wait for completion or exchange structured bytes through pipes.

```python
import subprocess
import sys

result = subprocess.run(
    [sys.executable, "-c", "print(2 + 3)"],
    capture_output=True,
    text=True,
    encoding="utf-8",
    check=True,
    timeout=5,
)
value = int(result.stdout)
```

The arguments list keeps executable and argument boundaries explicit. `check=True` raises for a nonzero exit. A timeout limits waiting, and captured output should be bounded for processes that might emit large streams. C++23 has no comparable portable process API with argument arrays, pipes, and timeouts. Use a suitable process library or the operating system's child-process APIs. `std::system` accepts a command string for processing by the host command processor. Keep externally supplied values out of shell command strings. [Python subprocess](https://docs.python.org/3/library/subprocess.html)

## Log useful context

Python's `logging` uses loggers, handlers, and formatters. Give modules named loggers with `logging.getLogger(__name__)`. Configure handler destinations and verbosity at the entry point. For example, `logger.info("read %d records", count)` keeps the format and argument separate. In C++, `std::cerr` is enough for small diagnostics. A larger application usually uses a logging library to add timestamps, levels, structured fields, and buffering.

Report the action and bounded context that helps someone fix a failure. A message such as “record 52 has an invalid score” is more useful than “bad input.” Keep standard output stable for scripts and online judges. Return a failing status when the program cannot produce its advertised result.

<!-- example -->

## Practice

1. How should a converter report a bad field while its standard output is redirected to another tool?
2. Why prefer a subprocess argument list for a filename containing spaces?

**Answers.** Emit diagnostics on standard error and return a nonzero status on failure. The list specifies one argument for the filename directly, so its spaces stay part of that argument.
