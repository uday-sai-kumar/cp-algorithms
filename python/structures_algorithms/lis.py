"""Reconstruct one longest increasing or nondecreasing subsequence."""

from bisect import bisect_left, bisect_right
from collections.abc import Sequence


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
