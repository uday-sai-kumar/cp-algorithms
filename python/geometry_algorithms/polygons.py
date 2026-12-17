"""Monotone-chain hull, logarithmic containment, and lattice counts."""

from collections.abc import Iterable, Sequence
from math import gcd

from .points import Point, cross, difference, on_segment, turn


def polygon_twice_area(vertices: Sequence[Point]) -> int:
    return sum(cross(p, vertices[(i + 1) % len(vertices)])
               for i, p in enumerate(vertices))


def convex_hull(points: Iterable[Point]) -> list[Point]:
    ordered = sorted(set(points))
    if len(ordered) < 2:
        return ordered

    def chain(sequence: Iterable[Point]) -> list[Point]:
        result = []
        for point in sequence:
            while len(result) > 1 and turn(result[-2], result[-1], point) <= 0:
                result.pop()
            result.append(point)
        return result[:-1]

    return chain(ordered) + chain(reversed(ordered))


def convex_contains(hull: Sequence[Point], p: Point) -> bool:
    if not hull:
        return False
    if len(hull) == 1:
        return p == hull[0]
    if len(hull) == 2:
        return on_segment(*hull, p)
    first = turn(hull[0], hull[1], p)
    last = turn(hull[0], hull[-1], p)
    if first < 0 or last > 0:
        return False
    if first == 0:
        return on_segment(hull[0], hull[1], p)
    if last == 0:
        return on_segment(hull[0], hull[-1], p)
    left, right = 1, len(hull) - 1
    while right - left > 1:
        middle = (left + right) // 2
        if turn(hull[0], hull[middle], p) >= 0:
            left = middle
        else:
            right = middle
    return turn(hull[left], hull[right], p) >= 0


def lattice_points(polygon: Sequence[Point]) -> tuple[int, int]:
    """Return (interior, boundary) for a simple lattice polygon."""
    if len(polygon) < 3:
        raise ValueError("need a simple lattice polygon")
    edges = (difference(polygon[(i + 1) % len(polygon)], p)
             for i, p in enumerate(polygon))
    boundary = sum(gcd(edge.x, edge.y) for edge in edges)
    return (abs(polygon_twice_area(polygon)) - boundary + 2) // 2, boundary
