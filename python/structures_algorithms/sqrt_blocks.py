"""Block sums with direct assignment and half-open range queries."""

from collections.abc import Sequence
from math import isqrt


class SqrtSum:
    def __init__(self, values: Sequence[int]) -> None:
        self._values = list(values)
        self._width = isqrt(len(values)) + 1
        self._sums = [sum(self._values[i:i + self._width])
                      for i in range(0, len(values), self._width)]

    def set(self, index: int, value: int) -> None:
        if not 0 <= index < len(self._values):
            raise IndexError("invalid index")
        self._sums[index // self._width] += value - self._values[index]
        self._values[index] = value

    def range_sum(self, left: int, right: int) -> int:
        if not 0 <= left <= right <= len(self._values):
            raise IndexError("invalid range")
        result = 0
        while left < right and left % self._width:
            result += self._values[left]
            left += 1
        while right - left >= self._width:
            result += self._sums[left // self._width]
            left += self._width
        while left < right:
            result += self._values[left]
            left += 1
        return result
