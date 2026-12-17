## Suspension is a control-flow mechanism

A coroutine can preserve its local execution state, suspend, and later resume. An ordinary subroutine call returns control to the caller when the function returns. A coroutine can yield control while retaining the state needed for its next step.

| Idea | C++23 | Python |
| --- | --- | --- |
| Yield a sequence lazily | `co_yield` with a generator or own coroutine type | `yield` in a generator |
| Await another operation | `co_await` with an awaitable and a suitable runtime | `await` inside an `async def` |
| Yield from asynchronous work | A library async-generator abstraction | `yield` in `async def`, consumed by `async for` |
| Run many operations | Scheduler or I/O runtime selected by the application | An `asyncio` event loop, tasks and groups |

The runnable C++ example is a **pull-driven synchronous generator**. It yields `1`, `2`, and `3` when its caller asks for each value. The Python example is an **asynchronous generator**. The event loop runs it, and each `await asyncio.sleep(0)` lets other ready tasks run before the generator yields. The outputs agree because both consumers request values in order.

## C++ coroutine mechanics

The compiler recognizes a coroutine through a coroutine keyword such as `co_yield`. A coroutine frame stores suspended state, parameters, and a **promise object** used by the transformation. The return type's `promise_type` defines parts of the protocol. A handle refers to the coroutine frame. Owning wrappers should prevent duplicate destruction and destroy the frame when finished.

- `initial_suspend()` controls whether the body starts immediately. The demo suspends initially, so the caller starts it with `advance()`.
- `yield_value(value)` records a yielded value and returns a suspension object. The reader sees the value through the promise while the coroutine is suspended.
- `unhandled_exception()` stores the exception for the consumer. `final_suspend()` leaves the completed frame available until its owner destroys it.
- `co_await` uses the awaiter protocol to decide whether to suspend, how to transfer control, and what value arrives on resumption. Suspension itself does not create a thread or schedule I/O.

C++23 adds `std::generator` where the standard library supports it. It provides a synchronous range with coroutine-backed iteration. An event loop, executor, asynchronous sockets, and cancellation policy come from the application or a runtime library. [C++ coroutines](https://en.cppreference.com/w/cpp/language/coroutines.html) · [C++ generator](https://en.cppreference.com/w/cpp/coroutine/generator.html)

## Python tasks and cancellation

Calling an ordinary Python `async def` returns a coroutine object. Run it by awaiting it in an executing coroutine or scheduling it as a task. Use `asyncio.run(main())` at a synchronous top-level entry point. Use `await` inside an existing event loop.

```python
import asyncio

async def read_score(value: int) -> int:
    await asyncio.sleep(0)
    return value

async def main() -> None:
    scores = await asyncio.gather(read_score(7), read_score(9))
    print(sum(scores))

asyncio.run(main())
```

Await operations that cooperate with the loop. A blocking file call, `time.sleep`, or long pure computation can stall other tasks on the same event-loop thread. For suitable blocking work, use `asyncio.to_thread` or a separate worker model. Use a semaphore or queue to limit simultaneous operations. `asyncio.wait_for` provides a timeout. `TaskGroup` in Python 3.11 and later groups task lifetimes and cancels remaining tasks on eligible failures while collecting errors. Let cancellation reach the manager and release resources in `finally` or `async with`. [Python asyncio tasks](https://docs.python.org/3/library/asyncio-task.html)

<!-- example -->

## Practice

1. Does changing `co_yield` to `co_await` create a background worker?
2. What happens if an async Python function calls `time.sleep(5)` directly?

**Answers.** The awaitable and the runtime determine when work proceeds. The C++ keyword alone does not start a worker. The Python call blocks the event-loop thread for that interval, so use an awaitable sleep or a compatible worker for blocking work.
