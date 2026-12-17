1. Store `"north|east|south"` in an owning string and create a `string_view` borrowing that live storage. The first `find('|')` gets offset 5. Starting the next search at offset 6 finds the other delimiter at 10.
2. Calculate `first + 1 = 6` and `second - first - 1 = 4`. C++ `substr(6, 4)` reads four characters beginning at 6, producing the view `east`.
3. Form views for `north`, `east`, and `south`. The append loop builds the owning string `north`, then `north / east`, then `north / east / south`. It inserts a separator only before fields after the first.
4. Searching for `"south"` finds offset 11. Searching for `"west"` returns `npos`, so `has_west` is false.
5. The four lines are `middle=east`, `south_at=11`, `west_present=no`, and `joined=north / east / south`.

<!-- python -->

1. Assign the text `"north|east|south"`. `find("|")` and the search starting at `first + 1` produce positions 5 and 10. Both searches succeed, so the error checks are skipped.
2. Slice `text[6:10]` to obtain `"east"`. Python's upper endpoint is exclusive. The other two slices produce `"north"` and `"south"`.
3. `" / ".join(fields)` combines the tuple in order, producing `"north / east / south"` with separators between fields.
4. `text.find("south")` returns 11, and the membership expression for `"west"` is false. The conditional expression selects `"no"`.
5. The f-strings print `middle=east`, `south_at=11`, `west_present=no`, and `joined=north / east / south`.
