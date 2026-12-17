"""Partition into nonempty consecutive groups with monotone leftmost argmins."""

from collections.abc import Callable


def partition_cost(size: int, groups: int, cost: Callable[[int, int], int]) -> int:
    if size == groups == 0:
        return 0
    if not 1 <= groups <= size:
        raise ValueError("invalid group count")
    previous = [0] + [cost(0, i) for i in range(1, size + 1)]
    current = [0] * (size + 1)

    def fill(begin: int, end: int, first_split: int, last_split: int) -> None:
        if begin >= end:
            return
        mid = (begin + end) // 2
        limit = min(last_split, mid - 1)
        best_split = first_split
        best = previous[best_split] + cost(best_split, mid)
        for candidate in range(first_split + 1, limit + 1):
            score = previous[candidate] + cost(candidate, mid)
            if score < best:
                best, best_split = score, candidate
        current[mid] = best
        fill(begin, mid, first_split, best_split)
        fill(mid + 1, end, best_split, last_split)

    for group in range(2, groups + 1):
        fill(group, size + 1, group - 1, size - 1)
        previous, current = current, previous
    return previous[size]
