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


def kth_smallest(values: Sequence[int], k: int, seed: int = 1) -> int:
    if not 0 <= k < len(values):
        raise IndexError("invalid order statistic")
    data = list(values)
    random = Random(seed)
    begin, end = 0, len(data)
    while True:
        pivot = data[random.randrange(begin, end)]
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
        if k < low:
            end = low
        elif k >= high:
            begin = high
        else:
            return pivot
