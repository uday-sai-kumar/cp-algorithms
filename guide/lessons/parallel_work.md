## Pick the right concurrency model

Concurrency organizes overlapping work. Parallelism runs work at the same time on multiple execution resources. For independent CPU tasks, partition the input and combine worker results. For waiting on many I/O operations, threads or an async event loop may overlap waits. A pool limits the number of active workers, and a queue provides backpressure.

| Model | Useful for | Main cost |
| --- | --- | --- |
| Threads and futures | Independent native work or waiting on I/O | Scheduling and synchronization in shared memory |
| Separate processes | Isolating state or parallel Python CPU work | Startup, serialization, and communication |
| Event loop and coroutines | Many operations that regularly await I/O | Cooperative scheduling requires yielding and async-compatible operations |
| Single-threaded code | Work with small inputs or inherently serial dependencies | Uses one execution worker |

The runnable example partitions the inclusive numbers 1 through 8 into the half-open intervals `[1,5)` and `[5,9)`. Each computes a local sum of squares. C++ uses `std::async(std::launch::async, ...)` so work begins asynchronously. C++ `future.get()` waits and retrieves the value or rethrows a stored exception. Python's executor returns a future and `.result()` retrieves or raises its outcome. The Python thread-pool demo teaches the work split and result API. A GIL-enabled CPython interpreter will often gain little for this pure Python CPU calculation. For coarse CPU tasks, consider a process pool, native operations that release the GIL, or a free-threaded build with compatible dependencies.

Python process pools serialize arguments and results, and worker entry points generally need to be importable. Use a top-level function and a main guard, especially with spawn-based startup. Reusing a pool and passing larger chunks can amortize overhead. Measure before choosing a worker count. [Python concurrent.futures](https://docs.python.org/3/library/concurrent.futures.html) · [Free-threaded Python](https://docs.python.org/3/howto/free-threading-python.html)

## What the C++ memory model provides

**Atomicity** guarantees that a particular atomic access is indivisible. **Ordering** controls which effects another thread may observe across different locations. **Happens-before** connects operations through program order and synchronization so a receiving thread can observe safely published state.

```cpp
#include <atomic>

int payload = 0;
std::atomic<bool> published{false};

void produce() {
    payload = 42;
    published.store(true, std::memory_order_release);
    published.notify_one();
}

int consume() {
    published.wait(false, std::memory_order_acquire);
    return payload;
}
```

The store changes the flag and the notification lets a blocked waiter resume. The example is a single publication. Seeing the release value with acquire semantics makes the producer's earlier write visible to the consumer. With multiple producers, repeated ready states, or mutable payload after publication, design a separate protocol or protect the invariant with a lock.

A `fetch_add(1, std::memory_order_relaxed)` is suitable for an independent statistic that is read after workers join. It does not publish unrelated data to other threads. Sequentially consistent atomic operations provide a stronger ordering default. Locks usually express multi-field invariants more clearly and can simplify review. Diagnose the protocol before removing synchronization to optimize performance. [C++ memory orders](https://en.cppreference.com/w/cpp/atomic/memory_order.html)

## Result ordering and contention

Keep result order explicit. A pool can complete the third task first while the caller needs to print in input order. Store results by input index or use an ordered mapping interface. Parallel reductions should combine associative results when order can change. Floating-point addition can vary slightly across groupings because of rounding. Use a defined order or tolerance where required.

Shared counters and adjacent counters on the same cache line can limit scalability. Collect per-worker results and merge them, as in the runnable example. Choose larger work chunks when small tasks spend most of their time waiting in the scheduler. Verify correctness and scaling at one and several workers, with the same input and acceptance checks. See [Complexity, benchmarking, and profiling](profiling.html).

<!-- example -->

## Practice

1. How could you adapt the Python demo to use processes for expensive work?
2. Why is a relaxed atomic flag alone insufficient for publishing an ordinary payload?

**Answers.** Use `ProcessPoolExecutor`, keep the worker function at module scope, and create the pool under the main guard. A relaxed operation gives atomic access to the flag but supplies no release/acquire synchronization for the payload.
