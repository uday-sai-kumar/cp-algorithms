"""Incremental intersection of directed half-planes inside convex bounds."""

from collections.abc import Iterable
from math import isfinite

from .circles import CirclePoint, _check_point


def intersect_half_planes(
    bounds: Iterable[CirclePoint], lines: Iterable[tuple[CirclePoint, CirclePoint]]
) -> list[CirclePoint]:
    polygon = list(bounds)
    for point in polygon:
        _check_point(point)

    for start, stop in lines:
        _check_point(start)
        _check_point(stop)
        dx, dy = stop.x - start.x, stop.y - start.y
        if (dx == dy == 0) or not (isfinite(dx) and isfinite(dy)):
            raise ValueError("half-plane needs a finite nonzero direction")
        if not polygon:
            continue

        def cross_side(p: CirclePoint) -> float:
            result = dx * (p.y - start.y) - dy * (p.x - start.x)
            if not isfinite(result):
                raise OverflowError("cross product overflow")
            return result

        clipped: list[CirclePoint] = []

        def push(point: CirclePoint) -> None:
            if not clipped or clipped[-1] != point:
                clipped.append(point)

        for i, a in enumerate(polygon):
            b = polygon[(i + 1) % len(polygon)]
            side_a, side_b = cross_side(a), cross_side(b)
            if side_a >= 0:
                push(a)
            if side_a < 0 < side_b or side_b < 0 < side_a:
                ratio = side_a / (side_a - side_b)
                push(CirclePoint(a.x + (b.x - a.x) * ratio, a.y + (b.y - a.y) * ratio))
        if len(clipped) > 1 and clipped[0] == clipped[-1]:
            clipped.pop()
        polygon = clipped
    return polygon
