"""Floating-point circle intersections and enclosing circles."""

from collections.abc import Iterable
from math import hypot, isfinite, sqrt
from random import Random
from typing import NamedTuple


class CirclePoint(NamedTuple):
    x: float
    y: float


class Circle(NamedTuple):
    center: CirclePoint
    radius: float


def _check_point(point: CirclePoint) -> None:
    if not isfinite(point.x) or not isfinite(point.y):
        raise ValueError("circle geometry requires finite coordinates")


def _check_circle(circle: Circle, epsilon: float) -> None:
    _check_point(circle.center)
    if not isfinite(circle.radius) or circle.radius < 0 or not 0 <= epsilon < 1:
        raise ValueError("invalid radius or relative tolerance")


def _distance(a: CirclePoint, b: CirclePoint) -> float:
    return hypot(a.x - b.x, a.y - b.y)


def _close(a: float, b: float, epsilon: float) -> bool:
    return abs(a - b) <= epsilon * max(a, b)


def circle_line_intersection(circle: Circle, a: CirclePoint, b: CirclePoint,
                             epsilon: float = 1e-12) -> list[CirclePoint]:
    """Intersect the boundary with the infinite line through distinct a and b."""
    _check_circle(circle, epsilon)
    _check_point(a)
    _check_point(b)
    length = _distance(a, b)
    if not 0 < length < float("inf"):
        raise ValueError("invalid line")
    ux, uy = (b.x - a.x) / length, (b.y - a.y) / length
    cx, cy = circle.center
    signed_gap = (cy - a.y) * ux - (cx - a.x) * uy
    gap = abs(signed_gap)
    tangent = _close(gap, circle.radius, epsilon)
    if gap > circle.radius and not tangent:
        return []
    foot = CirclePoint(cx + signed_gap * uy, cy - signed_gap * ux)
    if tangent:
        return [foot]
    ratio = gap / circle.radius
    half_chord = circle.radius * sqrt((1 - ratio) * (1 + ratio))
    return [
        CirclePoint(foot.x - ux * half_chord, foot.y - uy * half_chord),
        CirclePoint(foot.x + ux * half_chord, foot.y + uy * half_chord),
    ]


def circle_circle_intersection(a: Circle, b: Circle,
                               epsilon: float = 1e-12) -> list[CirclePoint] | None:
    """Return intersection points, or None for coincident positive-radius circles."""
    _check_circle(a, epsilon)
    _check_circle(b, epsilon)
    distance = _distance(a.center, b.center)
    if not isfinite(distance):
        raise OverflowError("center distance overflow")
    if distance == 0:
        if a.radius != b.radius:
            return []
        return [a.center] if a.radius == 0 else None

    scale = max(distance, a.radius, b.radius)
    d, r, s = distance / scale, a.radius / scale, b.radius / scale
    outer, difference = r + s, (a.radius - b.radius) / scale
    inner = abs(difference)
    outer_touch, inner_touch = _close(d, outer, epsilon), _close(d, inner, epsilon)
    if (d > outer and not outer_touch) or (d < inner and not inner_touch):
        return []
    if a.radius == 0:
        return [a.center]
    if b.radius == 0:
        return [b.center]

    ux = (b.center.x - a.center.x) / distance
    uy = (b.center.y - a.center.y) / distance
    along = (d + difference * outer / d) / 2
    base = CirclePoint(a.center.x + ux * (along * scale), a.center.y + uy * (along * scale))
    if outer_touch or inner_touch:
        return [base]
    height = scale * sqrt(max(0.0, (r - along) * (r + along)))
    return [CirclePoint(base.x - uy * height, base.y + ux * height),
            CirclePoint(base.x + uy * height, base.y - ux * height)]


def _diameter(a: CirclePoint, b: CirclePoint) -> Circle:
    center = CirclePoint(a.x + (b.x - a.x) / 2, a.y + (b.y - a.y) / 2)
    return Circle(center, max(_distance(center, a), _distance(center, b)))


def _circumcircle(a: CirclePoint, b: CirclePoint, c: CirclePoint) -> Circle:
    ux, uy = b.x - a.x, b.y - a.y
    vx, vy = c.x - a.x, c.y - a.y
    scale = max(abs(ux), abs(uy), abs(vx), abs(vy))
    if scale == 0:
        return Circle(a, 0)
    ux, uy, vx, vy = ux / scale, uy / scale, vx / scale, vy / scale
    determinant = 2 * (ux * vy - uy * vx)
    if determinant == 0:
        return max((_diameter(a, b), _diameter(a, c), _diameter(b, c)),
                   key=lambda circle: circle.radius)
    u2, v2 = ux * ux + uy * uy, vx * vx + vy * vy
    center = CirclePoint(a.x + scale * ((vy * u2 - uy * v2) / determinant),
                         a.y + scale * ((ux * v2 - vx * u2) / determinant))
    return Circle(center, max(_distance(center, point) for point in (a, b, c)))


# docs:begin enclosing-circle-iterative
def minimum_enclosing_circle(points: Iterable[CirclePoint], seed: int = 0,
                             epsilon: float = 1e-12) -> Circle | None:
    """Return the randomized incremental enclosing circle, or None for empty input."""
    if not 0 <= epsilon < 1:
        raise ValueError("invalid relative tolerance")
    order = list(points)
    for point in order:
        _check_point(point)
    if not order:
        return None
    Random(seed).shuffle(order)
    best = Circle(order[0], 0)

    def contains(circle: Circle, point: CirclePoint) -> bool:
        distance = _distance(circle.center, point)
        return distance <= circle.radius or _close(distance, circle.radius, epsilon)

    for i in range(1, len(order)):
        if contains(best, order[i]):
            continue
        best = Circle(order[i], 0)
        for j in range(i):
            if contains(best, order[j]):
                continue
            best = _diameter(order[i], order[j])
            for k in range(j):
                if not contains(best, order[k]):
                    best = _circumcircle(order[i], order[j], order[k])
    radius = max(_distance(best.center, point) for point in order)
    return Circle(best.center, max(best.radius, radius))
# docs:end enclosing-circle-iterative


# docs:begin enclosing-circle-recursive
def minimum_enclosing_circle_recursive(points: Iterable[CirclePoint], seed: int = 0,
                                       epsilon: float = 1e-12) -> Circle | None:
    if not 0 <= epsilon < 1:
        raise ValueError("invalid relative tolerance")
    order = list(points)
    for point in order:
        _check_point(point)
    if not order:
        return None
    Random(seed).shuffle(order)

    def cover(prefix: int, boundary: tuple[CirclePoint, ...]) -> Circle | None:
        fixed = len(boundary)
        if fixed == 3:
            return _circumcircle(*boundary)
        best = None
        if fixed == 1:
            best = Circle(boundary[0], 0)
        elif fixed == 2:
            best = _diameter(*boundary)
        for i in range(prefix):
            if best is not None:
                gap = _distance(best.center, order[i])
                if gap <= best.radius or _close(gap, best.radius, epsilon):
                    continue
            best = cover(i, (*boundary, order[i]))
        return best

    best = cover(len(order), ())
    assert best is not None
    radius = max(_distance(best.center, point) for point in order)
    return Circle(best.center, max(best.radius, radius))
# docs:end enclosing-circle-recursive
