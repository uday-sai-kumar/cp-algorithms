"""MEX, maximum subarray, and randomized order-statistic selection."""

from collections.abc import Sequence
from random import Random
from typing import NamedTuple


def mex(values: Sequence[int]) -> int:
    present = [False] * (len(values) + 1)
    for value in values:
        if 0 <= value < len(present):
            present[value] = True
    return present.index(False)


class MaximumSubarray(NamedTuple):
    sum: int
    left: int
    right: int


# docs:begin max-subarray-iterative
def maximum_subarray(values: Sequence[int]) -> MaximumSubarray:
    if len(values) == 0:
        raise ValueError("expected nonempty values")
    best = MaximumSubarray(values[0], 0, 1)
    start = current = 0
    for i, value in enumerate(values):
        if current < 0:
            current, start = 0, i
        current += value
        if current > best.sum:
            best = MaximumSubarray(current, start, i + 1)
    return best
# docs:end max-subarray-iterative


# docs:begin max-subarray-recursive
def maximum_subarray_recursive(values: Sequence[int]) -> MaximumSubarray:
    if len(values) == 0:
        raise ValueError("expected nonempty values")

    def better(*candidates: MaximumSubarray) -> MaximumSubarray:
        return max(candidates, key=lambda subarray: (subarray.sum, -subarray.right, -subarray.left))

    def solve(lo: int, hi: int) -> tuple[int, MaximumSubarray, MaximumSubarray, MaximumSubarray]:
        if hi - lo == 1:
            one = MaximumSubarray(values[lo], lo, hi)
            return one.sum, one, one, one
        mid = (lo + hi) // 2
        a_total, a_prefix, a_suffix, a_best = solve(lo, mid)
        b_total, b_prefix, b_suffix, b_best = solve(mid, hi)
        prefix = better(a_prefix, MaximumSubarray(a_total + b_prefix.sum, lo, b_prefix.right))
        suffix = better(b_suffix, MaximumSubarray(a_suffix.sum + b_total, a_suffix.left, hi))
        best = better(a_best, b_best, MaximumSubarray(a_suffix.sum + b_prefix.sum,
                                                      a_suffix.left, b_prefix.right))
        return a_total + b_total, prefix, suffix, best

    return solve(0, len(values))[3]
# docs:end max-subarray-recursive


def _partition_around(data: list[int], begin: int, end: int, pivot: int) -> tuple[int, int]:
    low = scan = begin
    high = end
    while scan < high:
        if data[scan] < pivot:
            data[scan], data[low] = data[low], data[scan]
            scan += 1
            low += 1
        elif data[scan] > pivot:
            high -= 1
            data[scan], data[high] = data[high], data[scan]
        else:
            scan += 1
    return low, high


# docs:begin quickselect-iterative
def kth_smallest(values: Sequence[int], k: int, seed: int = 1) -> int:
    if not 0 <= k < len(values):
        raise IndexError("invalid order statistic")
    data = list(values)
    random = Random(seed)
    begin, end = 0, len(data)
    while True:
        pivot = data[random.randrange(begin, end)]
        low, high = _partition_around(data, begin, end, pivot)
        if k < low:
            end = low
        elif k >= high:
            begin = high
        else:
            return pivot
# docs:end quickselect-iterative


# docs:begin quickselect-recursive
def quickselect_recursive(values: Sequence[int], k: int, seed: int = 1) -> int:
    if not 0 <= k < len(values):
        raise IndexError("invalid order statistic")
    data, random = list(values), Random(seed)

    def select(begin: int, end: int) -> int:
        pivot = data[random.randrange(begin, end)]
        low, high = _partition_around(data, begin, end, pivot)
        if k < low:
            return select(begin, low)
        if k >= high:
            return select(high, end)
        return pivot

    return select(0, len(data))
# docs:end quickselect-recursive
