1. Start with the row `"Ada, A.",7`. `parse_record` checks that the first character is a quote and begins accumulating the name at offset 1.
2. Append every character through the period, including the comma and space. The closing quote is followed by a comma, which tells the parser where the numeric field begins. A doubled quote would add one literal quote inside the name.
3. `from_chars` reads the remaining `7`, reports success, and ends at the row's final position. The returned pair is `("Ada, A.", 7)` and structured binding lets `main` print `Ada, A.:7`.
4. Apply the same checks to `"Grace",5`. The collected name is `Grace`, the number is 5, and the second line is `Grace:5`.

<!-- python -->

1. Open a `StringIO` containing both CSV rows. `csv.reader(..., strict=True)` applies CSV quoting rules to the incoming text.
2. For the first row the quoted comma stays in the first field, giving the two strings `["Ada, A.", "7"]`. `len(row) == 2` satisfies the example's record contract.
3. Unpack those fields into `name` and `score`. The reader returns strings, so `int(score)` converts `"7"` to 7 and the f-string prints `Ada, A.:7`.
4. The next row yields `["Grace", "5"]` and prints `Grace:5`. Exhausting the reader ends the loop and the context manager closes the input buffer.
