"""Best value under a capacity bound, with 0/1 or unbounded reuse."""

from collections.abc import Iterable
from functools import cache


# docs:begin best-value-iterative
def knapsack(items: Iterable[tuple[int, int]], capacity: int,
             unbounded: bool = False) -> int:
    if capacity < 0:
        raise ValueError("negative capacity")
    best = [0] * (capacity + 1)
    for weight, value in items:
        if weight <= 0:
            raise ValueError("weights must be positive")
        spaces = (range(weight, capacity + 1) if unbounded
                  else range(capacity, weight - 1, -1))
        for available in spaces:
            best[available] = max(best[available], best[available - weight] + value)
    return best[capacity]
# docs:end best-value-iterative


# docs:begin best-value-recursive
def knapsack_recursive(items: Iterable[tuple[int, int]], capacity: int,
                       unbounded: bool = False) -> int:
    if capacity < 0:
        raise ValueError("negative capacity")
    ordered = tuple(items)
    if any(weight <= 0 for weight, _ in ordered):
        raise ValueError("weights must be positive")

    @cache
    def solve(item: int, remaining: int) -> int:
        if item == len(ordered) or remaining == 0:
            return 0
        best = solve(item + 1, remaining)
        weight, value = ordered[item]
        if weight <= remaining:
            next_item = item if unbounded else item + 1
            best = max(best, value + solve(next_item, remaining - weight))
        return best

    return solve(0, capacity)
# docs:end best-value-recursive
