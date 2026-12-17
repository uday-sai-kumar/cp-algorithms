## Count work before measuring time

Asymptotic complexity explains how resource use grows. A linear method visiting each of `n` elements performs O(n) such steps. The nested loop in the runnable example visits each unordered pair once, so its count is `n(n-1)/2`, which is O(n²). At 100 elements, these counts are 100 and 4,950. At larger scale, this difference usually dominates a small per-step speedup.

Space complexity describes additional data retained as input grows. An iterative loop can use constant auxiliary space while a recursive DFS on a long chain can use linear call-stack space. Hidden allocation and copying still count. Examples include slicing a new list for every recursion step or copying a vector inside a tight loop. Know whether an API materializes or borrows its input.

## Benchmark comparable work

Measure a release build and a representative input. Separate parsing and formatting costs from the operation you want to compare. Run several sizes and repetitions, and record toolchain, machine, input and units. Let operations warm up where caching or the runtime matters. Compare distributions or medians to account for timing variation.

```sh
c++ -std=c++23 -O2 -DNDEBUG workload.cpp -o workload
python3 -m timeit -s 'values = list(range(1000))' 'sum(values)'
python3 -m cProfile -s cumulative workload.py
```

Keep a C++ benchmark computation observable by validating or reporting its result. An optimizer may remove work with no observable effects. Use `std::chrono::steady_clock` for elapsed time. Python's `timeit` handles repeated microbenchmark calls and disables cyclic GC during its timed operation by default. If GC is part of the workload, deliberately include it.

## Profile the whole application

A profile identifies where time or memory goes. **Self time** measures a function's own work. **Cumulative time** includes calls made from it. A wrapper may show long cumulative time while its callees contain the work that should be improved. Follow evidence from a representative run and repeat the measurement after editing.

| Symptom | First investigation |
| --- | --- |
| Runtime grows faster than expected | Count operations at multiple input sizes and inspect nested scans |
| Lots of allocations | Look for repeated copying, temporary strings or intermediate containers |
| Small work spends time in overhead | Batch work, avoid unnecessary scheduling, check profiling distortion |
| High peak memory on inputs with many objects | Inspect ownership, containers and long-lived references |
| Sanitizer detects invalid memory handling | Fix correctness, then benchmark a separate optimized build |

C++ sanitizers add instrumented checks and overhead. For a debug run on compatible compilers, `-g -O1 -fsanitize=address,undefined` is a common configuration. Python `tracemalloc` records Python allocation sites and lets you compare snapshots. Native allocations and total process use may need system instrumentation. See [Clocks and durations](dates_and_time.html) for the measurement code and [Memory and the runtime](memory_and_runtime.html) for allocation models. [Python timeit](https://docs.python.org/3/library/timeit.html) · [Python profiling](https://docs.python.org/3/library/profile.html)

<!-- example -->

## Practice

1. Roughly how do these loop counts change when `n` doubles?
2. Why can a profile highlight a different function after the first optimization?

**Answers.** The linear count doubles and the quadratic count approaches four times the earlier count. Removing the former bottleneck changes the time distribution, so measure the full workload again.
