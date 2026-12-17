"""Sum two counterclockwise convex polygons by merging edge directions."""

from collections.abc import Sequence

from .points import Point, cross, difference
from .polygons import convex_hull


def minkowski_sum(left: Sequence[Point], right: Sequence[Point]) -> list[Point]:
    def add(a: Point, b: Point) -> Point:
        return Point(a.x + b.x, a.y + b.y)

    if not left or not right:
        return []
    if min(len(left), len(right)) < 3:
        return convex_hull(add(a, b) for a in left for b in right)

    def rotate(vertices: Sequence[Point]) -> list[Point]:
        start = min(range(len(vertices)), key=lambda i: (vertices[i].y, vertices[i].x))
        return list(vertices[start:]) + list(vertices[:start])

    def half(edge: Point) -> bool:
        return edge.y < 0 or (edge.y == 0 and edge.x < 0)

    def before(a: Point, b: Point) -> bool:
        return half(a) < half(b) if half(a) != half(b) else cross(a, b) > 0

    left, right = rotate(left), rotate(right)
    current = add(left[0], right[0])
    result = []
    i = j = 0
    while i < len(left) or j < len(right):
        result.append(current)
        a = difference(left[(i + 1) % len(left)], left[i]) if i < len(left) else Point(0, 0)
        b = difference(right[(j + 1) % len(right)], right[j]) if j < len(right) else Point(0, 0)
        take_left = i < len(left) and (j == len(right) or not before(b, a))
        take_right = j < len(right) and (i == len(left) or not before(a, b))
        if take_left:
            current = add(current, a)
            i += 1
        if take_right:
            current = add(current, b)
            j += 1
    return result
