## Turn the statement into a contract

Identify the domain, constraints, output format, and edge cases. Decide whether indices are one-based in input and zero-based in your implementation. Choose a range convention and translate once at the boundary. Determine whether repeated values, negative weights, duplicate edges, or empty segments are valid. Write down the largest arithmetic intermediates, especially products and sums, before choosing C++ types.

For range-sum queries, suppose we receive an array of length `n` and `q` queries `[l,r)`. Re-summing the slice costs O(nq) time in the worst case. With `n=q=200000`, that growth is too large for a typical contest limit. Define `prefix[0]=0` and `prefix[i+1]=prefix[i]+a[i]`. Then `sum([l,r)) = prefix[r] - prefix[l]` because the elements before `l` cancel. Building uses O(n) time and space, and answering costs O(1) per query. For one-based inclusive endpoints `L,R`, the matching zero-based half-open interval is `[L-1,R)`.

## Choose by constraints

| Signal | Candidate technique | Check before using |
| --- | --- | --- |
| Many static range sums | Prefix sums | Sums fit the chosen representation |
| Point updates and prefix or range sums | Fenwick or segment tree | Indexing and operation assumptions |
| Unweighted shortest path | BFS | Queue exploration and visited timing |
| Nonnegative weighted shortest path | Dijkstra | Distance bounds and unreachable cases |
| Quality boundary with monotone predicate | Binary search on the answer | Correct endpoints and a proven monotone predicate |
| Many overlapping subproblems | Dynamic programming | State, transitions, base cases and evaluation order |
| State-space tree and a depth risk | Explicit stack for DFS or iterative DP | Preserve ordering and backtracking semantics |

The [topic catalog](../catalog.html) links to each method with working C++23 and Python code. For dynamic range queries, start with the [Fenwick tree](../reference/data_structures/fenwick.html) or [segment tree](../reference/data_structures/segment_tree.html). See [BFS](../reference/graph/breadth-first-search.html) for unweighted paths and [Dijkstra](../reference/graph/dijkstra.html) for nonnegative weights.

## Prepare a clean submission

1. Verify an example by hand and map every input token to the code.
2. Test an empty or minimum case, both ends of a range, repeated values, and the largest magnitude.
3. Write a direct oracle for small cases and compare it to your solution. See [Differential testing](differential_tests.html).
4. Run a worst-shape case for time, memory and stack depth. An unbalanced tree or long chain can matter more than a random input.
5. Match the judge's language and entry point. Use `-std=c++23` when offered and the actual supported Python version. Keep debug prints out of standard output.
6. Treat “wrong answer,” “time limit,” and “runtime error” as distinct reports. Wrong answer starts with a counterexample. Time limit starts with complexity and profiling. Runtime error starts with bounds, invalid state, overflow and recursion depth.

In C++, a 64-bit accumulator can still overflow if input bounds exceed it. Widen before multiplying and make sentinel arithmetic explicit. In Python, exact integers avoid fixed-width wrap, but large values still cost time and memory. Iteration often fits deep input better than recursion. See [Numbers](numbers.html) and [Iteration and recursion](recursion.html).

<!-- example -->

## Practice

1. Which prefix positions answer `[0,0)`, `[0,n)`, and `[n,n)`?
2. If an update replaces an array element between queries, when is a static prefix array still useful?

**Answers.** The first and last queries subtract equal prefixes and return zero. The full range is `prefix[n] - prefix[0]`. A static prefix array works for an immutable batch of queries. With frequent updates, a Fenwick or segment tree avoids rebuilding all later prefixes.
