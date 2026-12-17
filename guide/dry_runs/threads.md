1. Start with `total = 0` and one mutex. The lambda captures these objects by reference, so both workers share the same counter and lock.
2. Start two `std::jthread` workers. Each calls `deposit` and runs 51 iterations for `i` from 0 through 50.
3. For each iteration, the lock guard acquires the mutex, the thread increments `total`, and the guard releases the mutex at the end of that iteration. The worker order can vary, but after any `k` completed increments the protected value is `k`.
4. Exiting the inner scope destroys the thread objects and joins the workers. All `51 + 51 = 102` increments have completed before the final read, so `main` prints `total=102`.

<!-- python -->

1. Initialize `total = 0` and a `Lock`. The `nonlocal total` declaration makes `deposit` update the binding in the enclosing `main`.
2. Construct two `Thread` objects targeting that same function and call `start()` on each. Each worker executes the body of `range(51)` exactly 51 times.
3. Every `with lock:` block grants one worker exclusive access while it reads and updates the count. Which thread adds a particular increment is scheduling-dependent, but the protected counter progresses from 0 to 102.
4. Join both workers before reading the final binding. The f-string therefore prints `total=102`.
