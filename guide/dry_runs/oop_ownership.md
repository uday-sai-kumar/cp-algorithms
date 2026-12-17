1. On the successful path, `std::tmpfile()` returns an open file. `original` takes ownership as a `std::unique_ptr<std::FILE, CloseFile>` and passes the null check.
2. The move to `owner` transfers the handle and leaves `original` empty. `borrowed` is a reference to the file and has no ownership responsibility.
3. `std::fputs` writes the bytes `OK`. `std::fseek` returns the position to the start so `std::fread` can fill the first two bytes of `data`.
4. The third byte of the zero-initialized array remains the string terminator. Streaming `data` prints `read OK`.
5. `owner.reset()` invokes `CloseFile` to close the file. The borrow is unused after that point and the program prints `closed`.

<!-- python -->

1. The `with` statement creates a temporary binary file in read and write mode. The enter result is bound to `owner`.
2. `borrowed = owner` binds a second name to the same object. Writing `b"OK"` advances the file position and `seek(0)` returns it to the start.
3. `read(2)` obtains `b"OK"`. ASCII decoding produces `OK` and `print` emits `read OK`.
4. Leaving the `with` block closes the file. The `owner` name still refers to the object, so the program checks `owner.closed` and prints `closed`.
