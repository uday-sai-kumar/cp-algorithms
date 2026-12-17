## Built-ins and general-purpose utilities

Use this chapter to select a facility before reading the linked worked chapter. In C++, include the header for the operation or type directly. Python's built-ins are available in every module and its standard-library modules are imported by name.

| Operation | C++23 | Python |
| --- | --- | --- |
| Length and emptiness | Container `.size()`, `.empty()`, `std::size` | `len`, truth testing |
| Iterate with indices | Explicit counter or `views::enumerate` where supported | `enumerate(items, start=0)` |
| Iterate several sequences | `views::zip` where supported, or an indexed loop | `zip`, with `strict=True` to enforce equal lengths |
| Any or all match | `std::ranges::any_of`, `all_of`, `none_of` | `any`, `all` with a generator |
| Fold values | `std::accumulate` or `std::ranges::fold_left` where supported | `sum`, `functools.reduce` |
| Bundle values | `std::pair`, `std::tuple`, or a named struct | `tuple`, `NamedTuple`, or a dataclass |
| Express optional or alternative results | `std::optional`, `std::variant`, `std::expected` | Value or `None`, tagged data, exceptions, or explicit result classes |
| Generic callable | Template parameter for static dispatch, `std::function` for owning type erasure | Functions, bound methods, or objects with `__call__` |

A fold's initial value controls how the operation begins. In `std::accumulate(values.begin(), values.end(), 0LL)`, `0LL` makes the accumulator a `long long`. Python sums integers exactly subject to memory limits. Use `math.fsum` for a more accurate sum of floating-point terms. See [Numeric precision and fixed-width bits](precision_bits.html) and [Generic constraints](generic_constraints.html).

## Collections by workload

| Need | C++23 | Python |
| --- | --- | --- |
| Compact growable sequence | `vector` with contiguous objects | `list` of object references or `array.array` for native numeric storage |
| Fixed-size container | `array<T, N>` | Tuple for a fixed immutable sequence |
| Fast operations at both ends | `deque` | `collections.deque` |
| Fast key lookup on typical data | `unordered_map`, `unordered_set` | `dict`, `set` |
| Sorted keys and ordered bounds | `map`, `set`, `multiset` | Sorted sequences with `bisect`, or an ordered-container library |
| Smallest or largest queued item | `priority_queue` with the desired comparator | `heapq`, using a list as a min-heap |
| Frequency table | Map from value to count | `Counter` |
| Group values by key | Map to a container, often with insertion on subscription | `defaultdict(list)` |
| Immutable named record | Struct with an explicit const-facing interface | `namedtuple` or a frozen dataclass |
| Stacked lookup scopes | Several maps with first-hit lookup | `ChainMap` |

Use [Sequence containers](library_sequences.html), [Maps](library_maps.html), [Sets](library_sets.html), or [Queues and heaps](library_queues_heaps.html) to choose from their complexity and invalidation rules. [Counter](collections_counter.html), [defaultdict](collections_defaultdict.html), and the other chapters in [Collections and containers](../guide.html#collections-and-containers) include operations and edge cases.

## Standard modules beyond algorithms

| Task | C++23 facilities | Python facilities |
| --- | --- | --- |
| Text manipulation and formatting | `string`, `string_view`, `charconv`, `format`, stream formatting | `str`, f-strings, `format`, `textwrap`, `string` |
| Pattern matching | `<regex>` with an explicit grammar choice | `re` and compiled patterns |
| Paths, directories and files | `<filesystem>`, `<fstream>`, `<sstream>` | `pathlib`, `os`, `shutil`, `io`, `tempfile`, `glob` |
| Structured data | Character conversion and streams with a format parser | `json`, `csv`, `tomllib` from 3.11, `configparser`, `sqlite3`, `xml.etree.ElementTree` |
| Binary data | `<bit>`, `<cstdint>`, `std::byte`, `span` | `struct`, `memoryview`, `array`, `base64`, `binascii` |
| Compress and archive | Format-specific libraries | `gzip`, `bz2`, `lzma`, `zipfile`, `tarfile` |
| Time and calendars | `<chrono>` | `datetime`, `time`, `calendar`, `zoneinfo` |
| Math and statistics | `<cmath>`, `<numeric>`, `<complex>`, `<random>` | `math`, `cmath`, `statistics`, `decimal`, `fractions`, `random` |
| Concurrency | `<thread>`, `<mutex>`, `<atomic>`, `<future>`, synchronization headers | `threading`, `queue`, `concurrent.futures`, `multiprocessing`, `asyncio` |
| HTTP, sockets and URL parsing | Networking libraries or OS interfaces | `urllib.parse`, `urllib.request`, `http.client`, `socket`, `ssl` |
| Hash a file or make a secure token | Cryptographic libraries or OS APIs | `hashlib`, `hmac`, `secrets` |
| Command line and diagnostics | `argc/argv`, `std::cerr`, assertions and project tooling | `argparse`, `logging`, `warnings`, `traceback`, `pdb`, `faulthandler` |
| Program organization and introspection | Namespaces, modules, templates, type traits, source location | Packages, `importlib`, `inspect`, `typing`, `dataclasses`, `enum`, `abc` |
| Testing and measurement | Test harnesses, debugger, `steady_clock`, compiler sanitizers | `unittest`, `timeit`, `cProfile`, `tracemalloc` |

## Common recipes

- For a **file hash**, feed chunks of bytes to `hashlib.sha256().update(chunk)` and take the final `.hexdigest()`. A hash can check content against a trusted digest. An HMAC uses a shared secret to authenticate a message. C++ `std::hash` is for container lookup.
- For a **repeatable simulation**, use `random.Random(seed)` in Python or a seeded C++ engine such as `std::mt19937` with a distribution. For cryptographic unpredictability, use Python `secrets` or a system cryptographic facility.
- For a **file archive**, use `zipfile.ZipFile` and iterate `infolist()` to inspect names and uncompressed sizes. Before writing archive contents, enforce your extraction directory and size policy.
- For **URL components**, use `urllib.parse.urlsplit` to separate scheme, host, path, and query. Parsing a URL leaves validation to the caller. Use `urllib.parse.urlencode` to encode a mapping as query parameters.
- For **a small local database**, insert parameters through placeholders and commit related updates together. See the [CSV, JSON, TOML, and structured data chapter](data_formats.html) for a self-contained transaction example.
- For **timeouts**, choose a monotonic deadline and recalculate the remaining time after a wake-up. The [clock chapter](dates_and_time.html) and [thread chapter](threads.html) show the distinction between elapsed time and civil time.

Python includes most of these modules with its standard installation. Some rely on platform capabilities or packaging choices. A C++ header can require library support beyond the language mode. Check relevant version requirements in [Modern versions](modern_versions.html). [Python standard-library index](https://docs.python.org/3/library/index.html) · [C++ standard-library headers](https://en.cppreference.com/w/cpp/header.html)

<!-- example -->

## Practice

1. Which containers would you start with for a frequency table and a stream of rolling minimum-priority jobs?
2. You need elapsed time for a benchmark and a timestamp for a log. Which clock serves each?

**Answers.** Use a hash map or `Counter` for counts, and a heap for jobs ordered by priority. Use a steady or monotonic clock for the benchmark and a wall clock with a defined zone or UTC offset for the log.
