"""Length of an interval union and maximum Manhattan distance in 2D."""

from collections.abc import Iterable

from .points import Point


def interval_union_length(intervals: Iterable[tuple[int, int]]) -> int:
    ordered = sorted(intervals)
    if not ordered:
        return 0
    left, right = ordered[0]
    length = 0
    for start, stop in ordered:
        if start > stop:
            raise ValueError("interval left exceeds right")
        if start > right:
            length += right - left
            left = start
        right = max(right, stop)
    return length + right - left


def manhattan_diameter(points: Iterable[Point]) -> int:
    remaining = iter(points)
    first = next(remaining, None)
    if first is None:
        return 0
    min_sum = max_sum = first.x + first.y
    min_diff = max_diff = first.x - first.y
    for x, y in remaining:
        min_sum = min(min_sum, x + y)
        max_sum = max(max_sum, x + y)
        min_diff = min(min_diff, x - y)
        max_diff = max(max_diff, x - y)
    return max(max_sum - min_sum, max_diff - min_diff)


def lattice_floor_sum(n: int, m: int, a: int, b: int) -> int:
    """Sum floor((a*i + b)/m) for the integer positions i in [0, n)."""
    if n < 0 or m <= 0 or a < 0 or b < 0:
        raise ValueError("invalid floor-sum inputs")
    total = 0
    while n:
        quotient, a = divmod(a, m)
        whole, b = divmod(b, m)
        total += n * (n - 1) // 2 * quotient + n * whole
        upper = a * n + b
        if upper < m:
            break
        n, b = divmod(upper, m)
        a, m = m, a
    return total
