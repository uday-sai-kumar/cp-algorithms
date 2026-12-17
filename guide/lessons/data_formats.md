## A syntax is only part of a schema

A format defines how data is written. A **schema** defines which fields are required, their types and ranges, and what each value means. A JSON document can be syntactically valid while having a missing account ID, a negative count, or a string where the program expects a number. Separate decoding, validation, and conversion to the application's types.

| Format | Use it for | Check these details |
| --- | --- | --- |
| CSV | Tabular exchange with human-readable fields | Delimiter, quoting, newline handling, columns, encodings |
| JSON | Structured documents and messages | Required fields, number range, duplicate keys, nesting and size |
| TOML | Human-edited project configuration | Expected sections, valid keys, supported TOML version |
| SQLite | Local persistent tables and queries | Transaction boundaries, schema migrations, parameterized statements |
| Binary | Fixed-width or compact data | Sizes, byte order, bounds, and format version |

## Parse CSV fields as a stateful format

A comma inside a quoted CSV field is part of that field. Two adjacent quote characters within a quoted field represent a literal quote. A full CSV parser also handles records with newlines inside quotes. Python's `csv.reader` yields string fields and can be configured for the dialect used by your data. Open its file with `newline=""`. Convert and validate field types after parsing.

The C++ standard library provides streams, character conversion, and containers. For full CSV support, use an appropriate library or implement the documented dialect. The runnable C++ example deliberately uses a grammar with one quoted name and an unquoted integer. It recognizes doubled quotes, validates the delimiter, and checks `from_chars` consumed the entire score. The fixture consists of one logical record per line. Using this parser for multi-line CSV would require record assembly.

## JSON and configuration

```python
import json

data = json.loads('{"name":"Ada","count":2}')
if (not isinstance(data, dict)
        or not isinstance(data.get("name"), str)
        or type(data.get("count")) is not int
        or data["count"] < 0):
    raise ValueError("expected a name and nonnegative count")
encoded = json.dumps(data, ensure_ascii=False, allow_nan=False)
```

A Python `bool` is a subclass of `int`. Using `type(value) is int` here excludes true and false from the count. `allow_nan=False` avoids emitting JavaScript-style nonfinite numbers as JSON. Decide how to handle duplicate member names and large integers when another implementation will consume the result. Python's `tomllib.load` reads from a binary file in Python 3.11 and later. The module reads TOML. For writing configuration, a separate writer or controlled template handles comment and formatting requirements.

C++23 has no standard JSON or TOML API. Use a parser appropriate to the project or exchange a documented format both implementations support. A parser's output still needs schema and range validation. C++23 `std::expected<Record, Error>` can carry a validated value or a structured reason after parsing. See [Optional, variants, and structured errors](generic_results.html).

## Rows and transactions

Python's `sqlite3` wraps a SQL database stored locally. Use parameters to keep values distinct from SQL syntax. A transaction groups related updates so that they succeed or roll back together.

```python
import sqlite3

connection = sqlite3.connect(":memory:")
try:
    with connection:
        connection.execute("create table scores (name text, score integer)")
        connection.execute("insert into scores values (?, ?)", ("Ada", 7))
    row = connection.execute("select score from scores where name = ?", ("Ada",)).fetchone()
finally:
    connection.close()
```

A C++ SQLite build uses the SQLite API and links its library. The transaction and schema rules belong to SQLite and apply whichever front end calls it. [Python CSV](https://docs.python.org/3/library/csv.html) · [Python JSON](https://docs.python.org/3/library/json.html) · [Python SQLite](https://docs.python.org/3/library/sqlite3.html)

<!-- example -->

## Practice

1. Why does splitting `"Ada, A.",7` on every comma give the wrong columns?
2. What checks should follow parsing the JSON value `{"score": true}` when a nonnegative integer is expected?

**Answers.** The first comma appears inside the quoted name, so it belongs in the field. Check the top-level type, presence of the key, exact integer type as defined by your schema, and range. In Python, an `isinstance(value, int)` check alone would accept the Boolean.
