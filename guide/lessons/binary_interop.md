## Define a wire layout explicitly

A wire format tells independent programs which bytes to read. Define field width, byte order, valid range, and whether records have a header or version. In the runnable example, the record has a 32-bit unsigned ID followed by a 16-bit unsigned count. Fields use big-endian order, so the most significant byte appears first.

| Offset | Size | Field | Example bytes |
| --- | --- | --- | --- |
| 0 | 4 | Unsigned ID | `12 34 56 78` |
| 4 | 2 | Unsigned count | `00 2a` |

Python's `struct.pack(">IH", id, count)` uses big-endian byte order and fixed standard sizes for those format codes. Use `struct.calcsize(">IH")` and check the length before decoding, or use `unpack_from` after validating an offset and available bytes. In C++, an unsigned shift and narrowing to an 8-bit unsigned value select each byte explicitly. The `+byte` expression promotes a byte to an integer for stream output because `uint8_t` is commonly an alias of `unsigned char`.

## Object representation and boundaries

C++ structs can contain padding between and after members for alignment. A `std::uint32_t` has a known width when that type is available, yet its byte order in an object depends on the machine. Writing the raw bytes of a struct exposes padding and host representation. The layout of pointers and objects with virtual functions adds more implementation details.

`std::endian::native` reports the host's endianness as defined by the implementation. `std::byteswap` reverses the bytes of an integral value with a suitable representation. `std::bit_cast<To>(from)` works for suitable same-size trivially copyable types and transfers the bit representation. Those tools solve different problems. They fit only when the surrounding sizes and format are explicit. Reinterpreting arbitrary bytes as a pointer to a struct can violate alignment, type-access, or lifetime rules.

A checked decoder verifies minimum or exact length before field reads. It combines unsigned bytes with shifts or uses a byte decoder that already knows the target order. For variable-size records, validate the declared length against remaining input **before** allocating or slicing. Subtract from known available length to avoid checking an already-overflowed sum.

```python
import struct

def decode_record(data: bytes) -> tuple[int, int]:
    layout = struct.Struct(">IH")
    if len(data) != layout.size:
        raise ValueError("record must contain exactly six bytes")
    return layout.unpack(data)
```

## Interfacing between runtimes

An ABI describes details such as calling convention, type layout, and symbol names. To expose compiled functionality to Python, keep the boundary small and document who allocates and frees each buffer. A C-compatible interface can pass integer widths, pointers, lengths, and error codes. Python can call suitable native libraries through `ctypes`. Production bindings may also use a native extension or a binding layer. Specify argument and return types when using `ctypes`. Let each allocation be released by the component and allocator that own it. Keep C++ exceptions on the C++ side and translate them at the boundary.

The Python buffer protocol can expose contiguous or strided memory without copying. Check the element type, shape, stride, read-only flag, and lifetime before native access. A network or file format remains a separate contract even if both participants run on the same machine. [Python struct](https://docs.python.org/3/library/struct.html) · [Python ctypes](https://docs.python.org/3/library/ctypes.html) · [C++ object representation](https://en.cppreference.com/w/cpp/language/objects.html)

<!-- example -->

## Practice

1. How do the first four bytes change if the format switches to little endian?
2. Why might two processes compiled from the same C++ header disagree when they dump a struct's bytes?

**Answers.** The ID becomes `78 56 34 12`. Compiler, architecture, alignment, and byte order can change the representation. A defined byte format gives both programs the same field sizes, offsets, and byte order.
