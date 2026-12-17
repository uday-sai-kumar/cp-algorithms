1. Create the aggregate points `p = (1, 2)` and `q = (3, 4)`. The call to `operator+` receives them by value and sums their coordinates to construct `(4, 6)`.
2. Class template argument deduction gives `points` the type `std::array<Point, 3>`. It stores copies of `p` and `q` along with the sum.
3. Streaming `points[2]` uses the custom `operator<<`, which writes `Point(4, 6)`. The array size is 3, so the next line is `count=3`.
4. `p < q` uses the defaulted three-way comparison. The first coordinates compare as `1 < 3`, so the third line is `ordered=yes`.
5. The generated equality operator compares both coordinates of `p` with those of a new `Point{1, 2}`. They match, so the final line is `equal=yes`.

<!-- python -->

1. The dataclass-generated initializer creates `p = Point(1, 2)` and `q = Point(3, 4)`.
2. The expression `p + q` calls `Point.__add__`. Its type check accepts `q` and it returns a new `Point(4, 6)`. The list stores references to all three objects.
3. `print(points[2])` calls the sum's `__str__` and prints `Point(4, 6)`. `len(points)` then gives 3 and the next line is `count=3`.
4. The generated ordering compares the same-type field tuples `(1, 2)` and `(3, 4)`. The result is true, so it prints `ordered=yes`.
5. The generated equality compares `p` with a separate `Point(1, 2)`. Their field values match, so it prints `equal=yes`.
