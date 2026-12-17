## Identify who closes the resource

Ordinary values such as strings and vectors manage their own storage. A resource handle represents access to something whose cleanup has a specific effect, such as closing a file. Give the handle an owner and clearly delimit its borrows. C++ resource acquisition is initialization (RAII) ties resource cleanup to object lifetime. Python `with` ties a resource operation to a block and calls the context manager’s exit method when that block exits.

The C++ `File` type is a `std::unique_ptr` with a custom deleter. It owns the handle returned by `std::tmpfile`. `std::move(original)` allows the move constructor to transfer the handle, leaving `original` empty. The borrowed `std::FILE&` uses the same file without extending its lifetime. Resetting the owner immediately closes the file. Scope exit would have the same effect if the owner still held it. Avoid using the borrow after the close. [C++ unique pointer](https://eel.is/c++draft/unique.ptr)

The Python variables `owner` and `borrowed` refer to the same object. The name `borrowed` remains bound after the block, and attempts at file I/O then fail because that object is closed. Reference aliasing and resource lifetime are separate concerns. Use context management for predictable cleanup even while another object retains a reference. [Python context manager types](https://docs.python.org/3.10/library/stdtypes.html#typecontextmanager)

## Pick the ownership relation

Follow the C++ rule of zero by choosing members that already handle copying, moving, and destruction. Use `std::unique_ptr` for exclusive ownership, often created by `std::make_unique` for ordinary C++ objects. Use `std::shared_ptr` for genuinely shared ownership and `std::weak_ptr` when a relationship should observe a shared object without keeping it alive. A pair of owning pointers in a cycle can keep both objects alive. A weak pointer’s `lock()` returns a shared owner if the object is still alive. [C++ shared and weak pointers](https://eel.is/c++draft/util.smartptr)

Copying a C++ value object and sharing a resource are different policies. Ask whether callers need a new resource, a shared owner, or a temporary borrow. In Python, design who may close the resource, and use `with`, `try/finally`, or an explicit close operation at that boundary.

<!-- example -->

## Exercises and solutions

1. Remove `owner.reset()` while keeping the output after cleanup. Wrap the owner in an inner C++ scope and print `closed` after the inner scope exits.
2. What happens if the read step throws while the handle is owned? C++ destroys the owner during unwinding, and Python calls the file context manager’s exit method when leaving `with`.
