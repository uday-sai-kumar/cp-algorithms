"""Best value under a capacity bound, with 0/1 or unbounded reuse."""

from collections.abc import Iterable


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
