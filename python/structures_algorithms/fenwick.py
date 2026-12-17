"""Fenwick tree with linear construction and half-open sums."""

from collections.abc import Sequence


class Fenwick:
    def __init__(self, values: Sequence[int]) -> None:
        self._tree = [0] + list(values)
        for i in range(1, len(self._tree)):
            parent = i + (i & -i)
            if parent < len(self._tree):
                self._tree[parent] += self._tree[i]

    def add(self, index: int, delta: int) -> None:
        if not 0 <= index < len(self._tree) - 1:
            raise IndexError("invalid index")
        i = index + 1
        while i < len(self._tree):
            self._tree[i] += delta
            i += i & -i

    # docs:begin prefix-sum-iterative
    def prefix_sum(self, end: int) -> int:
        if not 0 <= end < len(self._tree):
            raise IndexError("invalid prefix")
        result = 0
        while end:
            result += self._tree[end]
            end -= end & -end
        return result
    # docs:end prefix-sum-iterative

    # docs:begin prefix-sum-recursive
    def prefix_sum_recursive(self, end: int) -> int:
        if not 0 <= end < len(self._tree):
            raise IndexError("invalid prefix")
        if end == 0:
            return 0
        return self._tree[end] + self.prefix_sum_recursive(end - (end & -end))
    # docs:end prefix-sum-recursive

    def range_sum(self, left: int, right: int) -> int:
        if left > right:
            raise IndexError("invalid range")
        return self.prefix_sum(right) - self.prefix_sum(left)
