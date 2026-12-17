1. Construct the `Result` aggregate `original` with `name = "oak"` and `score = 8`. Bind both members by `const` reference through the structured binding.
2. Construct `fallback` with only `"ash"`. The default member initializer sets its score to `0`.
3. Copy `original` to `updated` and set only the copy's score to `11`.
4. Read the original bindings, fallback score and updated members in that order to print `original=oak,8`, `default=0` and `replaced=oak,11`.
5. The final statement writes `fields=name,score` as a literal naming the two struct members.

<!-- python -->

1. Create the `Result` named tuple type with fields `name` and `score` and rightmost default `0`.
2. `Result._make(["oak", 8])` constructs the original tuple. Unpacking puts `oak` in `name` and `8` in `score`.
3. `Result("ash")` fills the omitted score with `0`. `_replace(score=11)` returns `Result(name='oak', score=11)` and leaves `original` unchanged.
4. Read the original values, fallback score and updated fields to print `original=oak,8`, `default=0` and `replaced=oak,11`.
5. `original._asdict()` gives a dictionary with keys `name`, then `score`. Joining those keys prints `fields=name,score`.
