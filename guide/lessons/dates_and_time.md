## Choose the representation first

A **duration** measures an amount of time. A **time point** locates an instant relative to a clock's epoch. A **calendar date** has a year, month, and day without a time of day. A **wall-clock date and time** becomes an unambiguous instant when it includes enough information to resolve its time zone and offset.

| Task | C++23 | Python |
| --- | --- | --- |
| Count elapsed time | `steady_clock::now()` and `duration` | `time.perf_counter()` or `time.monotonic()` |
| Get the current civil instant | `system_clock::now()` | `datetime.now(timezone.utc)` |
| Represent a date | `year_month_day` | `datetime.date` |
| Add whole days to a date | Convert through `sys_days` | Add `timedelta(days=n)` |
| Associate a time zone | `std::chrono::zoned_time` on a library with time zone support | `zoneinfo.ZoneInfo` |

Use a steady or monotonic clock for timeouts. The system clock can jump after clock synchronization or an administrator's change. A monotonic clock is suitable for an elapsed interval. Its reference point generally has no civil meaning.

```cpp
using Clock = std::chrono::steady_clock;
const auto start = Clock::now();
// Perform the operation.
const std::chrono::duration<double, std::milli> elapsed = Clock::now() - start;
const double milliseconds = elapsed.count();
```

```python
from time import perf_counter

start = perf_counter()
# Perform the operation.
milliseconds = (perf_counter() - start) * 1_000
```

A C++ `duration<Rep, Period>` carries a count and unit. The duration aliases `milliseconds` and `seconds` keep units visible. A conversion that discards a fractional count needs an explicit decision such as `duration_cast` or `floor`. In Python, `timedelta.total_seconds()` returns the entire interval in seconds, including its days. The `seconds` attribute is only the normalized within-day component.

## Dates and time zones

The runnable example advances across February 29. Calendar arithmetic by days is distinct from calendar arithmetic by months. A routine adding one month to January 31 must define what happens in February. C++ `year_month_day` can represent an invalid combination, so call `.ok()` after constructing from unconstrained fields. Python's `date(2024, 2, 30)` raises `ValueError`.

An **aware** Python `datetime` has meaningful zone or offset information. A **naive** datetime does not. `replace(tzinfo=...)` attaches a zone to existing wall-clock fields. `astimezone(...)` converts an aware instant to the corresponding fields in a different zone. During a fall-back transition one wall-clock time can occur twice. Python's `fold` distinguishes the two occurrences when the zone supports it. A spring-forward transition can skip wall-clock times entirely. With C++ `zoned_time`, inspect the library's conversion interface and choose explicitly how to handle ambiguous local times. Persist an unambiguous UTC instant and keep the named time zone separately if future local scheduling semantics matter. [Python datetime](https://docs.python.org/3/library/datetime.html) · [Python zoneinfo](https://docs.python.org/3/library/zoneinfo.html) · [C++ chrono](https://en.cppreference.com/w/cpp/chrono.html)

<!-- example -->

## Practice

1. Why can subtracting two local clock readings around a daylight-saving transition give an unexpected result?
2. Which clock would you use for a deadline three seconds from now?

**Answers.** Local civil time can repeat or skip hours. Convert to an unambiguous time scale for elapsed-time arithmetic. Use a monotonic or steady clock for the deadline so a wall-clock correction does not change its intended duration.
