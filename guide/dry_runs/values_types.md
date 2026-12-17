1. The string view `token` covers the three characters of `"-19"`. Brace initialization sets the destination integer `parsed` to `0`.
2. `end` points just beyond those three characters. `std::from_chars` consumes the minus sign and both digits, stores `-19`, and returns success with its cursor equal to `end`. Both checks pass.
3. The `double` named `measurement` holds `-3.75`. Converting it with `static_cast<int>` drops the fractional part toward zero and gives `-3`.
4. The view named `message` refers to the five characters of `"score"`. The first insertion sequence writes that text, a space, and `parsed`, producing `score -19`.
5. The next two lines use `truncated` and `message.size()`, so they read `truncated -3` and `letters 5`.

<!-- python -->

1. `token` starts as the string `"-19"`. Calling `int(token)` parses its sign and digits into the integer `-19`, which is bound to `parsed`.
2. `measurement` holds the float `-3.75`. The call `int(measurement)` truncates toward zero, so `truncated` becomes `-3`.
3. `message` is `"score"`. The first two calls to `print` separate their arguments with a space and write `score -19` and `truncated -3`.
4. `len(message)` counts five code points. The last call writes `letters 5`.
