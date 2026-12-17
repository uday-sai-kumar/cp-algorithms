1. Compile the pattern with one group for `[a-z]+` and another for `[0-9]+`, separated by the literal ` score=` after the initial `id=`.
2. `regex_match` accepts the entire input `id=oak score=27` and prints `valid=yes`.
3. Read capture `1` as `oak` and capture `2` as `27`, producing `id=oak` and `score=27`.
4. Replace each match of the single-character pattern `[0-9]` with `#`. Two digits are found, so print `censored=id=oak score=##`.
5. Format `0.375` with three fractional digits. `std::format` and the fixed-precision stream fallback both print `rate=0.375`.

<!-- python -->

1. Compile the raw-string pattern and apply `fullmatch` to `id=oak score=27`. The full input fits, so the truthy match gives `valid=yes`.
2. `match.groups()` returns the two captured strings `('oak', '27')`. Unpack and print `id=oak` and `score=27`.
3. `re.sub` finds both individual digits and replaces each with `#`, giving `censored=id=oak score=##`.
4. The f-string format `.3f` keeps three fractional digits and prints `rate=0.375`.
