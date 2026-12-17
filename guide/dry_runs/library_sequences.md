1. Create the owning vector `owner = [2, 4]` and copy both elements to `snapshot = [2, 4]`.
2. Borrow the vector through `std::span`. Assign `9` through `view.front()`, so `owner` becomes `[9, 4]` and the snapshot stays `[2, 4]`.
3. Leave the span's scope, then append `6` to the vector. The owner now contains `[9, 4, 6]`.
4. Read the first element of the independent copy and the first element of the owner to print `snapshot=2` and `owner=9`.
5. Read the vector's new length to print `after_append=3`.

<!-- python -->

1. Set `owner` to `[2, 4]` and take `owner[:]` to create a separate list with the same two values.
2. Replace slot `0` of `owner` with `9`. Its contents are `[9, 4]` and the copied list remains `[2, 4]`.
3. Append `6` to `owner`, giving `[9, 4, 6]`.
4. Index into the two lists to print `snapshot=2` and `owner=9`.
5. Apply `len(owner)` to print `after_append=3`.
