## Choose parsing and formatting tools

Fixed separators and fixed fields often work with `split`, `partition`, slicing or simple delimiter searches. Use regex when the input grammar has optional parts, repeated tokens or character classes. Python f-strings and `str.format` share a format specification supporting alignment, width, precision and numeric types. For example, `f'{rate:.3f}'` uses three fractional digits, and doubling a brace renders a literal brace. `!r` inserts a representation suitable for inspection. [Python format specification](https://docs.python.org/3.10/library/string.html#format-specification-mini-language)

C++ stream manipulators include `fixed`, `setprecision`, `setw`, `setfill`, `left` and `right`. Stream state such as `fixed` and precision persists, while a normal `setw` applies to the next formatted insertion. `std::format` offers format strings with explicit presentation types. Check `__cpp_lib_format` from `<version>` when the standard library may lack the facility. C++23 `std::print` has a separate `__cpp_lib_print` feature test. [C++ formatting library](https://eel.is/c++draft/format), [C++ library feature-test macros](https://eel.is/c++draft/version.syn)

## Match, search and replace

Python `re.compile` creates a pattern object. `fullmatch` checks the entire input, `match` checks the beginning and `search` finds a substring anywhere. An absent match returns `None`. Use `group`, `groups`, `groupdict` and `span` to extract captured fields and positions. `findall` returns a list whose shape depends on the capture groups, while `finditer` yields match objects. `split` separates by a regex, `sub` replaces occurrences, and `subn` also returns the replacement count. Useful flags include `IGNORECASE`, `MULTILINE`, `DOTALL`, `VERBOSE` and `ASCII` for Python character semantics. Raw strings reduce double escaping, and `re.escape` protects literal text when constructing patterns. [Python re](https://docs.python.org/3.10/library/re.html)

C++ `regex_match`, `regex_search`, `sregex_iterator` and `regex_replace` support similar workflows. `std::regex` defaults to modified ECMAScript grammar. Match results hold input iterators, so keep the source alive when reading captures. Match and output behavior can diverge across grammars. Use explicit ASCII classes when the problem means ASCII and test replacements independently. For capture references, Python replacement strings accept forms such as `\g<1>`, while default C++ replacement formatting uses `$1`. [C++ regex algorithms](https://eel.is/c++draft/re.alg)

<!-- example -->

## Exercise and answer

The pattern `[0-9]+` and input `'abc123'` produce a result with search. Do they pass full-string validation? No. The whole text contains non-digits, so `fullmatch` or `regex_match` rejects it. To preserve a group while surrounding it with brackets, use Python replacement `r'[\g<1>]'` or the C++ replacement `"[$1]"`.
