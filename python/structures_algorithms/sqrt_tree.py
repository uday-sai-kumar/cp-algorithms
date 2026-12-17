"""Sqrt tree for static, nonempty associative range folds in constant time."""

from collections.abc import Callable, Sequence
from dataclasses import dataclass
from typing import Generic, TypeVar

T = TypeVar("T")


@dataclass
class _Level(Generic[T]):
    span: int
    block: int
    prefixes: list[T]
    suffixes: list[T]
    between: list[list[list[T]]]


class SqrtTree(Generic[T]):
    def __init__(self, values: Sequence[T], combine: Callable[[T, T], T]) -> None:
        self._values = list(values)
        self._combine = combine
        self._levels: list[_Level[T]] = []
        exponent = (len(values) - 1).bit_length() if values else 0
        self._by_bit = [0] * exponent
        while exponent:
            child_bits = exponent // 2
            for bit in range(child_bits, exponent):
                self._by_bit[bit] = len(self._levels)
            self._levels.append(self._build_level(1 << exponent, 1 << child_bits))
            exponent = child_bits

    def _build_level(self, span: int, block: int) -> _Level[T]:
        values, combine = self._values, self._combine
        prefixes, suffixes = values.copy(), values.copy()
        between = []
        for start in range(0, len(values), span):
            stop = min(start + span, len(values))
            totals = []
            for begin in range(start, stop, block):
                end = min(begin + block, stop)
                for i in range(begin + 1, end):
                    prefixes[i] = combine(prefixes[i - 1], values[i])
                for i in range(end - 2, begin - 1, -1):
                    suffixes[i] = combine(values[i], suffixes[i + 1])
                totals.append(prefixes[end - 1])
            rows = []
            for first, total in enumerate(totals):
                row = [total]
                for last in range(first + 1, len(totals)):
                    row.append(combine(row[-1], totals[last]))
                rows.append(row)
            between.append(rows)
        return _Level(span, block, prefixes, suffixes, between)

    def query(self, left: int, right: int) -> T:
        if not 0 <= left < right <= len(self._values):
            raise IndexError("invalid range")
        right -= 1
        if left == right:
            return self._values[left]

        bit = (left ^ right).bit_length() - 1
        level = self._levels[self._by_bit[bit]]
        first = (left % level.span) // level.block
        last = (right % level.span) // level.block
        result = level.suffixes[left]
        if first + 1 < last:
            rows = level.between[left // level.span]
            result = self._combine(result, rows[first + 1][last - first - 2])
        return self._combine(result, level.prefixes[right])
