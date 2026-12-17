1. Build the original vector in the order `Iris 9`, `Pavel 6`, `Mina 9`.
2. Passing it to `stable_rank(results, &Result::score)` deduces `Item = Result` and `Key = int Result::*`. The by-value parameter copies the vector, so the original stays in the input order.
3. The member-pointer projection selects each score. `std::ranges::greater{}` puts the two 9s before the 6.
4. The stable sort keeps Iris ahead of Mina because Iris appeared first among the two tied records. The function returns the reordered vector.
5. The loop visits the returned records by const reference and prints `Iris 9`, `Mina 9`, and `Pavel 6` on successive lines.

<!-- python -->

1. Build three frozen `Result` objects and store them in a list in the order Iris, Pavel, Mina.
2. `stable_rank` calls `sorted` with `lambda record: record.score` as its key. The key values for the input records are 9, 6, and 9.
3. Sorting with `reverse=True` puts the 9s first while preserving the input order of those two tied records. The result is a new list of references to the existing objects.
4. The loop reads each record's name and score. It prints `Iris 9`, `Mina 9`, and `Pavel 6` on successive lines.
