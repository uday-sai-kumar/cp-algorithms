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


# docs:begin floor-sum-iterative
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
# docs:end floor-sum-iterative


# docs:begin floor-sum-recursive
def lattice_floor_sum_recursive(n: int, m: int, a: int, b: int) -> int:
    """Count lattice heights using one smaller denominator per recursive step."""
    if n < 0 or m <= 0 or a < 0 or b < 0:
        raise ValueError("invalid floor-sum inputs")

    def sum_terms(count: int, divisor: int, slope: int, intercept: int) -> int:
        if not count:
            return 0
        quotient, slope = divmod(slope, divisor)
        whole, intercept = divmod(intercept, divisor)
        terms = count * (count - 1) // 2 * quotient + count * whole
        next_count, next_intercept = divmod(slope * count + intercept, divisor)
        if next_count == 0:
            return terms
        return terms + sum_terms(next_count, slope, divisor, next_intercept)

    return sum_terms(n, m, a, b)
# docs:end floor-sum-recursive
