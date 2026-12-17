1. With no extra command-line arguments, `argc` is 1 because `argv[0]` holds the invocation name. Initialize `limit` to 3.
2. The `argc == 3` condition is false, so the short-circuit check never reads `argv[1]`. The usage-error condition `argc != 1` is also false.
3. The program reaches the output statement with the default still intact and prints `limit=3`.
4. With `--limit 7`, the first branch would instead parse the text `"7"`. Since the conversion consumes all characters and the result is nonnegative, it would print `limit=7`.

<!-- python -->

1. Create an `ArgumentParser` and register `--limit` with an integer converter and default 3.
2. With no extra arguments, `parse_args()` creates a namespace with `args.limit = 3`. The integer converter is used for a supplied argument.
3. The explicit check `args.limit < 0` is false, so the f-string prints `limit=3`.
4. If the user passes `--limit 7`, the parser converts `"7"` to an integer and puts it in the namespace. A negative integer reaches `parser.error`, while invalid integer text fails during argument parsing.
