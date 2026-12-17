"""Point-set and range-add variants of a half-open range-sum segment tree."""

from collections.abc import Sequence


class SegmentSum:
    def __init__(self, values: Sequence[int]) -> None:
        self._size = len(values)
        self._tree = [0] * self._size + list(values)
        for node in range(self._size - 1, 0, -1):
            self._tree[node] = self._tree[2 * node] + self._tree[2 * node + 1]

    def set(self, index: int, value: int) -> None:
        if not 0 <= index < self._size:
            raise IndexError("invalid index")
        node = index + self._size
        self._tree[node] = value
        while node > 1:
            node //= 2
            self._tree[node] = self._tree[2 * node] + self._tree[2 * node + 1]

    def range_sum(self, left: int, right: int) -> int:
        if not 0 <= left <= right <= self._size:
            raise IndexError("invalid range")
        left += self._size
        right += self._size
        result = 0
        while left < right:
            if left % 2:
                result += self._tree[left]
                left += 1
            if right % 2:
                right -= 1
                result += self._tree[right]
            left //= 2
            right //= 2
        return result


class LazySegmentSum:
    def __init__(self, values: Sequence[int]) -> None:
        self._size = len(values)
        self._base = 1 << (max(1, self._size) - 1).bit_length()
        self._sums = [0] * (2 * self._base)
        self._sums[self._base:self._base + self._size] = values
        self._pending = [0] * (2 * self._base)
        for node in range(self._base - 1, 0, -1):
            self._sums[node] = self._sums[2 * node] + self._sums[2 * node + 1]

    def _check_range(self, left: int, right: int) -> None:
        if not 0 <= left <= right <= self._size:
            raise IndexError("invalid range")

    def add(self, left: int, right: int, delta: int) -> None:
        self._check_range(left, right)
        if left < right:
            self._add(1, 0, self._base, left, right, delta)

    def _add(self, node: int, start: int, end: int,
             left: int, right: int, delta: int) -> None:
        if right <= start or end <= left:
            return
        if left <= start and end <= right:
            self._pending[node] += delta
            self._sums[node] += delta * (end - start)
            return
        middle = (start + end) // 2
        self._add(2 * node, start, middle, left, right, delta)
        self._add(2 * node + 1, middle, end, left, right, delta)
        self._sums[node] = (self._sums[2 * node] + self._sums[2 * node + 1]
                            + self._pending[node] * (end - start))

    # docs:begin lazy-range-sum-recursive
    def range_sum(self, left: int, right: int) -> int:
        self._check_range(left, right)
        if left == right:
            return 0

        def visit(node: int, start: int, end: int, inherited: int) -> int:
            if right <= start or end <= left:
                return 0
            if left <= start and end <= right:
                return self._sums[node] + inherited * (end - start)
            middle = (start + end) // 2
            inherited += self._pending[node]
            return (visit(2 * node, start, middle, inherited)
                    + visit(2 * node + 1, middle, end, inherited))

        return visit(1, 0, self._base, 0)
    # docs:end lazy-range-sum-recursive

    # docs:begin lazy-range-sum-iterative
    def range_sum_iterative(self, left: int, right: int) -> int:
        self._check_range(left, right)
        if left == right:
            return 0
        result = 0
        stack = [(1, 0, self._base, 0)]
        while stack:
            node, start, end, inherited = stack.pop()
            if right <= start or end <= left:
                continue
            if left <= start and end <= right:
                result += self._sums[node] + inherited * (end - start)
                continue
            middle = (start + end) // 2
            inherited += self._pending[node]
            stack.append((2 * node + 1, middle, end, inherited))
            stack.append((2 * node, start, middle, inherited))
        return result
    # docs:end lazy-range-sum-iterative
