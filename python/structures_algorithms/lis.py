"""Reconstruct one longest increasing or nondecreasing subsequence."""

from bisect import bisect_left, bisect_right
from collections.abc import Sequence
from functools import cache


def lis_indices(values: Sequence[int], strict: bool = True) -> list[int]:
    tails: list[int] = []
    last: list[int] = []
    predecessor = [-1] * len(values)
    locate = bisect_left if strict else bisect_right
    for i, value in enumerate(values):
        position = locate(tails, value)
        if position:
            predecessor[i] = last[position - 1]
        if position == len(tails):
            tails.append(value)
            last.append(i)
        else:
            tails[position] = value
            last[position] = i

    answer = []
    i = last[-1] if last else -1
    while i >= 0:
        answer.append(i)
        i = predecessor[i]
    return answer[::-1]


# docs:begin subsequence-length-iterative
def lis_length_iterative(values: Sequence[int], strict: bool = True) -> int:
    ending = [1] * len(values)
    for i, value in enumerate(values):
        for j in range(i):
            if values[j] < value or (not strict and values[j] == value):
                ending[i] = max(ending[i], ending[j] + 1)
    return max(ending, default=0)
# docs:end subsequence-length-iterative


# docs:begin subsequence-length-recursive
def lis_length_recursive(values: Sequence[int], strict: bool = True) -> int:
    @cache
    def ending(i: int) -> int:
        best = 1
        for j in range(i):
            if values[j] < values[i] or (not strict and values[j] == values[i]):
                best = max(best, ending(j) + 1)
        return best

    return max((ending(i) for i in reversed(range(len(values)))), default=0)
# docs:end subsequence-length-recursive
