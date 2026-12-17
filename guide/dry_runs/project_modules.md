1. Define `total` inside `namespace report`. The qualified name `report::total` tells C++ exactly which function `main` is calling.
2. Create the array `{3, 4, 5}` and pass it to `report::total`. The `std::span<const int>` parameter refers to those three elements without copying the array and gives the function read-only access.
3. Start `result` at 0. The range loop visits 3, 4, and 5, so the running result takes the values 3, 7, and 12.
4. Return 12 to `main`, where the output stream combines the label, the returned integer, and a newline to produce `total=12`.

<!-- python -->

1. Running this file directly gives it the name `"__main__"`. Python first defines `total` and `main`. The main guard then calls `main`.
2. Inside the f-string, `total([3, 4, 5])` passes a list. The `Iterable[int]` annotation describes the operations and element type the function expects.
3. The built-in `sum` consumes the three items with a default starting value of 0, yielding `0 + 3 + 4 + 5 = 12`.
4. The f-string inserts 12 into the message and `print` emits `total=12`. An import makes both functions available and skips the guarded call.
