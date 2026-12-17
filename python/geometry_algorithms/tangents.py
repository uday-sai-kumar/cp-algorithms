"""Common tangent lines of two circles with positive radius."""

from math import copysign, isfinite, sqrt
from typing import NamedTuple

from .circles import Circle, _check_circle, _close, _distance


class TangentLine(NamedTuple):
    a: float
    b: float
    c: float


def common_tangents(first: Circle, second: Circle,
                    epsilon: float = 1e-12) -> list[TangentLine] | None:
    _check_circle(first, epsilon)
    _check_circle(second, epsilon)
    if first.radius == 0 or second.radius == 0:
        raise ValueError("positive radii required")
    distance = _distance(first.center, second.center)
    if not isfinite(distance):
        raise OverflowError("center distance overflow")
    if distance == 0:
        return None if first.radius == second.radius else []
    ux = (second.center.x - first.center.x) / distance
    uy = (second.center.y - first.center.y) / distance
    lines = []
    for side in (1, -1):
        offset = side * second.radius - first.radius
        if not isfinite(offset):
            raise OverflowError("radius sum overflow")
        touching = _close(distance, abs(offset), epsilon)
        if abs(offset) > distance and not touching:
            continue
        projection = copysign(1.0, offset) if touching else min(1.0, max(-1.0, offset / distance))
        height = sqrt((1 - projection) * (1 + projection))
        for mirror in (1, -1):
            a = ux * projection - mirror * uy * height
            b = uy * projection + mirror * ux * height
            lines.append(TangentLine(a, b, first.radius - a * first.center.x - b * first.center.y))
            if touching:
                break
    return lines
