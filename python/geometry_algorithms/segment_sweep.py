"""Sweep for one intersecting pair, using a sorted active list."""

from bisect import bisect_left
from collections.abc import Sequence
from fractions import Fraction

from .points import Point, segments_intersect

Segment = tuple[Point, Point]


def _normalized(segments: Sequence[Segment]) -> list[Segment]:
    result = []
    for a, b in segments:
        if max(abs(a.x), abs(a.y), abs(b.x), abs(b.y)) > 500_000:
            raise ValueError("coordinates exceed the exact sweep bound")
        result.append((a, b) if a <= b else (b, a))
    return result


def _height(segment: Segment, x: int | Fraction) -> Fraction:
    a, b = segment
    return (a.y * (b.x - x) + b.y * (x - a.x)) / Fraction(b.x - a.x)


def find_intersecting_segments(input_segments: Sequence[Segment]) -> tuple[int, int] | None:
    segments = _normalized(input_segments)
    events: dict[int, tuple[list[int], list[int], list[int]]] = {}
    for index, (a, b) in enumerate(segments):
        if a.x == b.x:
            events.setdefault(a.x, ([], [], []))[2].append(index)
        else:
            events.setdefault(a.x, ([], [], []))[0].append(index)
            events.setdefault(b.x, ([], [], []))[1].append(index)

    def meet(a: int, b: int) -> bool:
        return segments_intersect(*segments[a], *segments[b])

    active: list[int] = []
    for x, (starts, stops, vertical) in sorted(events.items()):
        def height(index: int) -> Fraction:
            return _height(segments[index], x)

        def key(index: int) -> tuple[Fraction, int]:
            return height(index), index

        for index in starts:
            pos = bisect_left(active, key(index), key=key)
            if pos < len(active) and meet(index, active[pos]):
                return index, active[pos]
            if pos > 0 and meet(index, active[pos - 1]):
                return index, active[pos - 1]
            active.insert(pos, index)

        previous = None
        for index in sorted(vertical, key=lambda i: segments[i][0].y):
            a, b = segments[index]
            if previous is not None and segments[previous][1].y >= a.y:
                return previous, index
            previous = index
            at = bisect_left(active, a.y, key=height)
            if at < len(active) and height(active[at]) <= b.y:
                return index, active[at]

        for index in stops:
            pos = bisect_left(active, key(index), key=key)
            if 0 < pos < len(active) - 1 and meet(active[pos - 1], active[pos + 1]):
                return active[pos - 1], active[pos + 1]
            del active[pos]
    return None
