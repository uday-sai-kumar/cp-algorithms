"""Partition into nonempty consecutive groups with monotone leftmost argmins."""

from collections.abc import Callable


def partition_cost(size: int, groups: int, cost: Callable[[int, int], int]) -> int:
    return _partition_cost(size, groups, cost, iterative=False)


def partition_cost_iterative(size: int, groups: int, cost: Callable[[int, int], int]) -> int:
    return _partition_cost(size, groups, cost, iterative=True)


def _partition_cost(size: int, groups: int, cost: Callable[[int, int], int],
                    iterative: bool) -> int:
    if size == groups == 0:
        return 0
    if not 1 <= groups <= size:
        raise ValueError("invalid group count")
    previous = [0] + [cost(0, i) for i in range(1, size + 1)]
    current = [0] * (size + 1)

    def compute_mid(mid: int, first_split: int, last_split: int) -> int:
        limit = min(last_split, mid - 1)
        best_split = first_split
        best = previous[best_split] + cost(best_split, mid)
        for candidate in range(first_split + 1, limit + 1):
            score = previous[candidate] + cost(candidate, mid)
            if score < best:
                best, best_split = score, candidate
        current[mid] = best
        return best_split

    # docs:begin partition-row-recursive
    def fill_row(begin: int, end: int, first_split: int, last_split: int) -> None:
        if begin >= end:
            return
        mid = (begin + end) // 2
        split = compute_mid(mid, first_split, last_split)
        fill_row(begin, mid, first_split, split)
        fill_row(mid + 1, end, split, last_split)
    # docs:end partition-row-recursive

    # docs:begin partition-row-iterative
    def fill_row_iterative(begin: int, end: int, first_split: int, last_split: int) -> None:
        stack = [(begin, end, first_split, last_split)]
        while stack:
            left, right, first, last = stack.pop()
            if left >= right:
                continue
            mid = (left + right) // 2
            split = compute_mid(mid, first, last)
            stack.append((mid + 1, right, split, last))
            stack.append((left, mid, first, split))
    # docs:end partition-row-iterative

    fill = fill_row_iterative if iterative else fill_row
    for group in range(2, groups + 1):
        fill(group, size + 1, group - 1, size - 1)
        previous, current = current, previous
    return previous[size]
