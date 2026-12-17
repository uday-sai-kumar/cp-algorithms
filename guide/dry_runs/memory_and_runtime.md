1. Create an aligned 128-byte buffer and make it the initial storage for the monotonic memory resource `arena`.
2. Construct the resource-backed vector `source` with values `[1, 2, 3]`. Construct `snapshot` by copying those values into a separate vector.
3. Create `borrowed`, a span over `source`. Writing `borrowed[1] = 9` updates the zero-based second element in the original vector. The two vectors now contain `[1, 9, 3]` and `[1, 2, 3]`.
4. Print their second elements as `source=9` and `snapshot=2`. At scope exit, the span and both vectors are destroyed before the resource and its initial buffer.

<!-- python -->

1. Create `source = array("i", [1, 2, 3])`, a mutable buffer of native C-style integers.
2. Take the full slice `source[:]`. The slice makes an independent array, so `snapshot` has its own copy of the three values.
3. Enter a `memoryview(source)` context. Its second element accesses the same buffer as `source[1]`, so assigning 9 changes `source` to `[1, 9, 3]`. `snapshot` still contains `[1, 2, 3]`.
4. The context releases the view. Read the second element of each array and print `source=9` and `snapshot=2`.
