## Streams, paths, and encodings

A **path** names a location. A **stream** provides a sequence of bytes or text from a file, terminal, buffer, or another source. A **file descriptor** or handle is an operating-system resource held by an open file. Open files are finite resources. In C++, let a stream wrapper leave scope to close its file. In Python, use `with` so the file closes on normal completion and when an exception leaves the block.

| Task | C++23 | Python |
| --- | --- | --- |
| Build a portable path | `std::filesystem::path("data") / "scores.txt"` | `Path("data") / "scores.txt"` |
| Read text by line | `std::getline(input, line)` | `for line in input` |
| Parse whitespace-separated input | `input >> token` | `line.split()` |
| Read bytes | `std::ifstream(path, std::ios::binary)` | `path.open("rb")` |
| Append logs | Use `std::ios::app` | Use mode `"a"` |
| Process in memory | `std::istringstream` / `std::ostringstream` | `io.StringIO` / `io.BytesIO` |

For C++, narrow streams typically carry bytes. Treat UTF-8 as a format contract and validate or decode in a Unicode-aware layer if the task needs character semantics. Python text streams decode bytes to `str` using a specified encoding such as `encoding="utf-8"`. In binary mode Python reads `bytes` and applies neither text decoding nor newline conversion. See [Unicode and byte strings](text_bytes.html).

## Check opening, parsing, and writing separately

```cpp
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

void scan(const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("could not open input");
    }
    for (std::string line; std::getline(in, line); ) {
        // Validate or process this line.
    }
    if (in.bad() || !in.eof()) {
        throw std::runtime_error("could not finish reading");
    }
}
```

C++ stream state distinguishes end-of-file from extraction or I/O failures. Write the loop around a successful read. EOF is usually observed only when an attempt reaches the end. A loop that tests `!in.eof()` before reading can process an old value or loop on a format failure. A successful token extraction still needs conversion checks. The runnable example uses `from_chars` and checks both its error code and whether the complete token was consumed.

```python
from pathlib import Path

def read_counts(path: Path) -> list[int]:
    with path.open("r", encoding="utf-8") as source:
        return [int(line.strip()) for line in source if line.strip()]
```

Here a malformed item raises `ValueError`. A missing path raises `FileNotFoundError`. Decode failures raise `UnicodeDecodeError`. Handle the conditions that the caller can recover from and keep useful context such as the file and line number. For a large file, process each line or yield results to bound memory use.

Writes may first land in userspace or OS buffers. Explicitly close and check a C++ output stream when write success matters. In Python, closing through the context manager flushes the wrapper and can report I/O errors. To publish a complete replacement, write a temporary sibling, then replace the destination using the filesystem's rename or replace semantics. Requirements such as crash durability also involve the OS and filesystem.

## Temporary files and structured data

Python's `tempfile.TemporaryDirectory` creates a directory and cleans it up on context exit. In C++, `std::filesystem::temp_directory_path()` returns the parent location. An application still needs to create its own unique temporary file or directory with appropriate collision handling and cleanup. Keep delimiter and newline rules with the format. For example, use `newline=""` when passing a file to Python's CSV reader so the CSV parser handles line boundaries itself. See [Structured data](data_formats.html). [Python input and output](https://docs.python.org/3/tutorial/inputoutput.html) · [C++ filesystem](https://en.cppreference.com/w/cpp/filesystem.html)

<!-- example -->

## Practice

1. How would you adapt the example to count tokens from a file without retaining all token strings?
2. Why can a successful open still lead to an incomplete output file?

**Answers.** Pass an `ifstream` through the extraction loop or iterate a Python file and split each line. Reuse the token buffer or line and update only the running counters. Later writes can fail or remain buffered, so check write and close results at the point where the program promises a completed file.
