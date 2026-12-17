"""Binary search and integer or real ternary minimization."""

from collections.abc import Callable
from math import isfinite


# docs:begin first-true-iterative
def first_true(lo: int, hi: int, pred: Callable[[int], bool]) -> int:
    if lo > hi:
        raise ValueError("reversed interval")
    while lo < hi:
        mid = lo + (hi - lo) // 2
        if pred(mid):
            hi = mid
        else:
            lo = mid + 1
    return lo
# docs:end first-true-iterative

# docs:begin first-true-recursive
def first_true_recursive(lo: int, hi: int, pred: Callable[[int], bool]) -> int:
    if lo > hi:
        raise ValueError("reversed interval")

    def search(left: int, right: int) -> int:
        if left == right:
            return left
        mid = left + (right - left) // 2
        if pred(mid):
            return search(left, mid)
        return search(mid + 1, right)

    return search(lo, hi)
# docs:end first-true-recursive


def ternary_min_integer(lo: int, hi: int, f: Callable[[int], float]) -> int:
    if lo > hi:
        raise ValueError("reversed interval")
    while hi - lo > 2:
        third = (hi - lo) // 3
        p, q = lo + third, hi - third
        if f(p) > f(q):
            lo = p + 1
        else:
            hi = q
    return min(range(lo, hi + 1), key=f)


def ternary_min_real(
    lo: float, hi: float, f: Callable[[float], float], iterations: int = 80
) -> float:
    if not isfinite(lo) or not isfinite(hi) or lo > hi or iterations < 0:
        raise ValueError("invalid interval or iteration count")
    for _ in range(iterations):
        p = lo * (2 / 3) + hi * (1 / 3)
        q = lo * (1 / 3) + hi * (2 / 3)
        if p == q:
            break
        if f(p) > f(q):
            lo = p
        else:
            hi = q
    return lo * 0.5 + hi * 0.5
