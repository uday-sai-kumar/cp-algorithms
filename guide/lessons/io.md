## Read the input format as a specification

Standard input is the stream supplied to a program. Standard output is where a batch judge expects the answers. Treat the problem's input description as a grammar. Here the first integer is the number of cases. Each case starts with a length, then contains exactly that many integer values. Whitespace separates tokens, so an array may span several lines. The code relies on well-formed contest input.

For the example, the first case has length 3 and values `7 -3 5`. Their sum is 9. The second has length 4 and produces 10. Both implementations reset the total inside the case loop. If a case has zero values, the loop is skipped and its sum is zero. Choose an accumulator type based on the largest running sum, which can exceed the size of any single input. [Integers, arithmetic, and bits](numbers.html).

## Choose token or line input

C++ `std::cin >> value` extracts a token. The `>>` operator ignores the usual whitespace when reading integers. The sample disables synchronization with C streams and unties `cin` from `cout` for batch input. After disabling synchronization, keep the sample on C++ streams throughout. When line boundaries, spaces, or empty strings matter, use `std::getline` and handle any newline left by preceding token reads.

Python's `sys.stdin.buffer.read().split()` reads the entire remaining input as bytes, splits it into tokens, and passes them through `int` as the iterator advances. This suits many batch tasks and uses memory proportional to input size. For huge inputs, use line-based reading through `sys.stdin.buffer` or `input()` and process each line as it arrives. A loop over fixed-sized input chunks needs to preserve an unfinished token across a chunk boundary.

<!-- example -->

## Match the output contract

Use one answer per line for this example. A shell redirect such as `./solution < sample.txt` feeds the file to standard input. Add `> actual.txt` to save stdout and compare it with the expected output. Diagnostics can go to standard error during debugging, then be removed for submission. An interactive judge needs a distinct approach. Write a query, flush the output promptly, then read the next reply. Waiting to read a response before the judge has received the query can leave both programs blocked. [Set up, build, and run your first program](setup.html).

## Exercises and solutions

1. What output follows input tokens `3 0 1 -4 2 6 7`?
   **Solution.** There are three cases, of lengths 0, 1, and 2. Their totals are 0, -4, and 13 on separate lines.
2. A problem reads full names, one per line. What goes wrong if you split all input on whitespace?
   **Solution.** The split discards the distinction between spaces inside a name and line separators. Read the name lines separately and strip only line endings when spaces are significant.
