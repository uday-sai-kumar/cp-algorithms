## Storage, values, and ownership

Storage is the region where bytes reside. An **object lifetime** is the interval in which those bytes represent a live object that the program may use through its type. C++ distinguishes automatic storage duration for ordinary locals, static duration for globals and static locals, thread duration, and dynamic allocation. A local vector object can have automatic duration while its element storage is allocated dynamically. A pointer or reference indicates access, and ownership must be apparent in the surrounding type or contract.

Python variables bind names to objects. Binding a second name to an object extends the set of references and shares the same value. A CPython list usually stores references to separate element objects. An `array.array` stores compact homogeneous C-format numeric values. A Python buffer view can share those bytes. See [Copying and mutability](copy_mutability.html) for the language-level rules and [Ownership](oop_ownership.html) for the resource-management patterns.

## Borrowed memory

| Borrow | Storage owner | Safe use |
| --- | --- | --- |
| C++ `T&` or `T*` | Caller, container, or RAII object | Keep the referred-to object alive and honor invalidation rules |
| C++ `std::span<T>` | Array or contiguous container | Pass address and length together, and keep elements at the same addresses |
| C++ `string_view` | String storage | Avoid temporaries and operations that replace the backing bytes |
| Python `memoryview` | Object exposing a buffer such as `bytearray` or `array` | Work with the exported shape and format and release the view when done |
| Python `weakref.ref` | Other strong references keep the referent alive | Call the weak reference once and check the returned object before using it |

A C++ span carries the pointer and length. It neither copies nor keeps the container alive. If `vector::push_back` grows the allocation, spans into the old allocation are invalid. Python's buffer protocol lets a view retain access to its exporter. Many exporters reject resizing while a buffer is exported. Call `.release()` or use `with memoryview(obj) as view`. Python indexing a memoryview follows its element type and shape, so use `cast` only when length, format, and layout allow it.

## Allocation strategies

Use ordinary containers first. When a workload allocates many short-lived objects, an **arena** can amortize allocation by taking chunks from a larger region and returning the whole region together. C++ memory resources let allocator-aware containers receive a resource at runtime.

In the demo, the resource uses an aligned local byte buffer and may request extra storage from its upstream resource when that buffer is full. Declare the arena before its containers so reverse destruction order destroys the containers first. A monotonic resource does not usually reclaim individual allocations when containers free them. Release the region only after every object and borrower is finished with it.

Python's allocator strategy is implementation-dependent. CPython typically uses reference counting for ordinary object lifetimes and cyclic garbage collection for reference cycles. Resource cleanup should still use `with` or an explicit close. Python implementations can differ in when they reclaim unreachable objects. The `gc` module can examine or control cyclic collection in CPython. Use `weakref` for an observer or cache entry that should not extend the lifetime.

## How the programs execute

The C++ implementation generally preprocesses and parses source, checks types and instantiates templates, then emits optimized machine code for the target. The optimizer may inline calls, eliminate unused computations, or change instruction order if it preserves the required observations of a well-defined program. Keep debugging builds and release builds in your tests. Undefined behavior can make optimization appear to change the rules because the language gives that execution no required result.

CPython compiles source to bytecode held in code objects and runs that bytecode in an interpreter. A running function has execution state including local bindings and the current instruction. CPython can cache bytecode for imported modules in `__pycache__`. The cache speeds future imports and does not contain the results of module-level execution. The `dis` module can inspect the instructions for the current interpreter. Bytecode and specialization are implementation details that can change between releases. For timing and memory decisions, profile the interpreter and workload you actually deploy. [Python dis](https://docs.python.org/3/library/dis.html)

## Cost and diagnosis

- For a compact numeric buffer, compare `vector<T>`, `array.array`, and an ordinary Python list using equivalent workloads.
- Use AddressSanitizer and UndefinedBehaviorSanitizer in a supported C++ toolchain to find many lifetime and bounds mistakes. A clean run covers the execution paths tested.
- Python `tracemalloc` compares Python allocation samples. Native library allocations and total process memory can require other OS or profiler counters.
- Analyze cycles, large long-lived containers, and retained callbacks before assuming allocator tuning is the solution. [Python data model](https://docs.python.org/3/reference/datamodel.html) · [Python memoryview](https://docs.python.org/3/library/stdtypes.html#memoryview) · [C++ polymorphic memory resources](https://en.cppreference.com/w/cpp/memory/memory_resource.html)

<!-- example -->

## Practice

1. What happens if a span into `source` survives a vector reallocation?
2. What happens to the snapshot in the demo when the borrowed view changes an element?

**Answers.** The old span can dangle, so acquire a new view after the allocation-changing operation. The snapshot owns separate storage, so its element stays at the previous value.
