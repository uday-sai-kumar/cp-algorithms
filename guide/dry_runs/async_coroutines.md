1. Call `ticks()`. The coroutine creates its promise and returns a `Ticks` object owning its handle. `initial_suspend()` pauses execution before the loop body.
2. The first `advance()` resumes the coroutine. At `i = 1`, `co_yield i` stores 1 in `promise.current` and suspends. The coroutine is still active, so the caller prints `tick=1`.
3. The second `advance()` resumes just after the first yield, increments `i`, and suspends after storing 2. The third does the same for 3. Each successful advance lets `main` print the corresponding line `tick=2` or `tick=3`.
4. The fourth resume continues beyond the last yield, advances `i` to 4, and reaches the end of the coroutine. At final suspension `handle_.done()` is true, so `advance()` returns false before another print.
5. Destroying `source` destroys the suspended coroutine frame through its handle. The demo drives each step through these calls on the caller's thread.

<!-- python -->

1. `asyncio.run(main())` creates an event loop and runs the main coroutine. `ticks()` gives `async for` an asynchronous generator it can request values from.
2. On the first request, the generator enters `range(1, 4)` with `i = 1`. `await asyncio.sleep(0)` suspends cooperatively. After resuming, `yield i` delivers 1 to the consumer, which prints `tick=1`.
3. The next two requests resume after each yield, take the next loop value, await again, and deliver 2 then 3. The consumer prints `tick=2` and `tick=3` in that order.
4. The fourth request finds the generator finished. The async iteration ends, `main` returns, and `asyncio.run` closes the loop.
