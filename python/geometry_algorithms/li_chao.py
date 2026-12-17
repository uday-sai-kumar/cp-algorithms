"""Discrete Li Chao tree for minimum affine-line queries."""

from bisect import bisect_left
from collections.abc import Iterable
from typing import NamedTuple


class AffineLine(NamedTuple):
    slope: int
    intercept: int

    def at(self, x: int) -> int:
        return self.slope * x + self.intercept


class LiChaoMin:
    def __init__(self, coordinates: Iterable[int]) -> None:
        self._xs = sorted(set(coordinates))
        if not self._xs:
            raise ValueError("need at least one x-coordinate")
        self._tree: list[AffineLine | None] = [None] * (4 * len(self._xs))

# docs:begin li-chao-insert-recursive
    def add(self, line: AffineLine) -> None:
        def insert(node: int, left: int, right: int, candidate: AffineLine) -> None:
            saved = self._tree[node]
            if saved is None:
                self._tree[node] = candidate
                return
            middle = (left + right) // 2
            better_left = candidate.at(self._xs[left]) < saved.at(self._xs[left])
            better_mid = candidate.at(self._xs[middle]) < saved.at(self._xs[middle])
            if better_mid:
                self._tree[node], candidate = candidate, saved
            if right - left == 1:
                return
            if better_left != better_mid:
                insert(2 * node, left, middle, candidate)
            else:
                insert(2 * node + 1, middle, right, candidate)

        insert(1, 0, len(self._xs), line)

# docs:end li-chao-insert-recursive

# docs:begin li-chao-insert-iterative
    def add_iterative(self, line: AffineLine) -> None:
        node, left, right = 1, 0, len(self._xs)
        while True:
            saved = self._tree[node]
            if saved is None:
                self._tree[node] = line
                return
            middle = (left + right) // 2
            better_left = line.at(self._xs[left]) < saved.at(self._xs[left])
            better_mid = line.at(self._xs[middle]) < saved.at(self._xs[middle])
            if better_mid:
                self._tree[node], line = line, saved
            if right - left == 1:
                return
            if better_left != better_mid:
                node, right = 2 * node, middle
            else:
                node, left = 2 * node + 1, middle
# docs:end li-chao-insert-iterative

    def query(self, x: int) -> int | None:
        position = bisect_left(self._xs, x)
        if position == len(self._xs) or self._xs[position] != x:
            raise ValueError("x outside the registered coordinates")
        node, left, right = 1, 0, len(self._xs)
        best = None
        while True:
            line = self._tree[node]
            if line is not None:
                value = line.at(x)
                best = value if best is None else min(best, value)
            if right - left == 1:
                return best
            middle = (left + right) // 2
            if position < middle:
                node, right = 2 * node, middle
            else:
                node, left = 2 * node + 1, middle
