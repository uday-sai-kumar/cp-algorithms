"""Vertical-slab index for an embedded planar edge subdivision."""

from bisect import bisect_left, bisect_right
from collections.abc import Sequence
from fractions import Fraction
from typing import NamedTuple

from .points import Point
from .segment_sweep import Segment, _height, _normalized


class LocatedEdge(NamedTuple):
    id: int
    on_edge: bool


class SlabPointLocator:
    def __init__(self, edges: Sequence[Segment]):
        self._edges = _normalized(edges)
        self._xs = sorted({p.x for segment in self._edges for p in segment})
        self._vertical: dict[int, list[int]] = {}
        for i, (a, b) in enumerate(self._edges):
            if a.x == b.x:
                self._vertical.setdefault(a.x, []).append(i)
        for ids in self._vertical.values():
            ids.sort(key=lambda i: self._edges[i][0].y)
        self._slabs = []
        for left, right in zip(self._xs, self._xs[1:]):
            middle = Fraction(left + right, 2)
            ids = [i for i, (a, b) in enumerate(self._edges) if a.x <= left and right <= b.x]
            ids.sort(key=lambda i: _height(self._edges[i], middle))
            self._slabs.append(ids)

    def query(self, p: Point) -> LocatedEdge | None:
        if max(abs(p.x), abs(p.y)) > 500_000:
            raise ValueError("query exceeds the exact sweep bound")
        if not self._xs or not self._xs[0] <= p.x <= self._xs[-1]:
            return None
        vertical = self._vertical.get(p.x, [])
        position = bisect_right(vertical, p.y, key=lambda i: self._edges[i][0].y)
        if position > 0 and p.y <= self._edges[vertical[position - 1]][1].y:
            return LocatedEdge(vertical[position - 1], True)
        right = bisect_left(self._xs, p.x)
        candidates = []
        if right > 0:
            candidates.append(self._slabs[right - 1])
        if self._xs[right] == p.x and right < len(self._slabs):
            candidates.append(self._slabs[right])

        def height(index: int) -> Fraction:
            return _height(self._edges[index], p.x)

        best = None
        for slab in candidates:
            position = bisect_left(slab, p.y, key=height)
            if position < len(slab) and height(slab[position]) == p.y:
                return LocatedEdge(slab[position], True)
            if position > 0 and (best is None or height(slab[position - 1]) > height(best)):
                best = slab[position - 1]
        return None if best is None else LocatedEdge(best, False)
