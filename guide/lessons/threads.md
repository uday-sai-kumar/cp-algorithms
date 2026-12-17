## Shared state and synchronization

A **thread** runs code within a process. Threads normally share access to the process's objects and files. A **race condition** occurs when results depend on an uncontrolled execution order. In C++, conflicting accesses to the same memory location in different threads with at least one write and no required synchronization form a data race unless the accesses meet the atomic rules. A C++ data race gives undefined behavior.

The expression `total += 1` has a logical read-compute-write sequence. A **mutex** grants exclusive access to a critical section. Protect all accesses to a shared invariant with the same locking policy. The demo uses C++ `lock_guard` and Python `with lock:` to release locks automatically. A thread join waits for the worker's completion. The examples read the result after both worker threads are joined. C++ `jthread` joins at destruction when joinable and can pass a cooperative stop token to a compatible callable.

| Task | C++23 | Python |
| --- | --- | --- |
| Start and join | `std::jthread` or `std::thread` with explicit lifetime handling | `threading.Thread`, `.start()`, `.join()` |
| Guard shared data | `std::mutex` and `std::lock_guard` | `threading.Lock` with `with` |
| Wait on a predicate | `std::condition_variable` and `std::unique_lock` | `threading.Condition` and `.wait_for(predicate)` |
| Send items to workers | A guarded queue and condition variable | `queue.Queue` |
| Return a result or exception | `std::future` with a suitable producer | `concurrent.futures.Future` |

## Wait for work with a predicate

A condition variable lets a worker sleep until shared state might have changed. The predicate remains the source of truth. A notification can be observed after another thread already consumed the item, and waiting may wake without any relevant change.

```cpp
std::unique_lock lock(mutex);
condition.wait(lock, [&] { return finished || !jobs.empty(); });
if (!jobs.empty()) {
    // Remove one job while holding the lock.
}
```

A producer adds an item while holding the mutex and notifies a waiter. A consumer removes an item under the same mutex and normally releases it before doing the expensive work. Define a shutdown predicate such as `finished && jobs.empty()`, or use one sentinel per consumer with a Python queue. A bounded queue adds backpressure. `queue.Queue.join()` waits for enqueued items to receive corresponding `task_done()` calls. It has a different purpose from `Thread.join()`.

## Avoid lock-order bugs

- Keep work under a lock small and consistent with the invariant. Avoid callbacks or blocking I/O while holding a lock unless the design explicitly accounts for re-entry and waiting.
- If a transfer needs two locks, acquire them in one order everywhere. In C++, `std::scoped_lock(a, b)` handles joint acquisition of several mutexes. In Python, choose a stable ordering in the application.
- Define who signals cancellation and how workers observe it. A stop token or `threading.Event` is a cooperative signal. A blocked resource may need separate wake-up handling.
- Handle exceptions at the worker boundary. An exception escaping a C++ thread's top-level function causes termination. Python threads ordinarily report unhandled exceptions through an exception hook. A future makes failure observable when retrieving a result.

Standard GIL-enabled CPython builds generally execute Python bytecode in one thread at a time. Threads still overlap many blocking I/O operations, and some native code releases the GIL. Free-threaded builds have different execution characteristics. In either case, rely on explicit synchronization for multi-step shared-state operations. See [Parallel work and the memory model](parallel_work.html). [Python threading](https://docs.python.org/3/library/threading.html) · [C++ multithreading](https://en.cppreference.com/w/cpp/language/multithread.html)

<!-- example -->

## Practice

1. Why does printing the running total before both workers join change the program's correctness?
2. Why use a predicate around a condition-variable wait?

**Answers.** The read can overlap a worker's update, and the result may be incomplete. The predicate makes the consumer recheck actual shared state after every wake-up. The notification is a prompt to inspect state.
