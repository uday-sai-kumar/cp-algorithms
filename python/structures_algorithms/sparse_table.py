"""Static range minimum queries over nonempty half-open ranges."""

from collections.abc import Sequence


class SparseMinTable:
    def __init__(self, values: Sequence[int]) -> None:
        self._size = len(values)
        self._levels = [list(values)]
        width = 2
        while width <= self._size:
            previous = self._levels[-1]
            self._levels.append([
                min(previous[start], previous[start + width // 2])
                for start in range(self._size - width + 1)
            ])
            width *= 2

    def minimum(self, left: int, right: int) -> int:
        if not 0 <= left < right <= self._size:
            raise IndexError("invalid range")
        level = (right - left).bit_length() - 1
        width = 1 << level
        minima = self._levels[level]
        return min(minima[left], minima[right - width])
