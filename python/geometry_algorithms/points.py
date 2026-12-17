"""Exact integer point, line, and segment predicates."""

from math import gcd
from typing import NamedTuple


class Point(NamedTuple):
    x: int
    y: int


def difference(a: Point, b: Point) -> Point:
    return Point(a.x - b.x, a.y - b.y)


def dot(a: Point, b: Point) -> int:
    return a.x * b.x + a.y * b.y


def cross(a: Point, b: Point) -> int:
    return a.x * b.y - a.y * b.x


def turn(a: Point, b: Point, c: Point) -> int:
    return cross(difference(b, a), difference(c, a))


def on_segment(a: Point, b: Point, p: Point) -> bool:
    return (
        turn(a, b, p) == 0
        and min(a.x, b.x) <= p.x <= max(a.x, b.x)
        and min(a.y, b.y) <= p.y <= max(a.y, b.y)
    )


def segments_intersect(a: Point, b: Point, c: Point, d: Point) -> bool:
    def opposite(x: int, y: int) -> bool:
        return x < 0 < y or y < 0 < x

    abc, abd = turn(a, b, c), turn(a, b, d)
    cda, cdb = turn(c, d, a), turn(c, d, b)
    return (
        (opposite(abc, abd) and opposite(cda, cdb))
        or (abc == 0 and on_segment(a, b, c))
        or (abd == 0 and on_segment(a, b, d))
        or (cda == 0 and on_segment(c, d, a))
        or (cdb == 0 and on_segment(c, d, b))
    )


def line_through(p: Point, q: Point) -> tuple[int, int, int]:
    """Return canonical integer coefficients of a*x + b*y + c = 0."""
    if p == q:
        raise ValueError("line needs two distinct points")
    a, b, c = q.y - p.y, p.x - q.x, cross(q, p)
    factor = gcd(a, b, c)
    if a < 0 or (a == 0 and b < 0):
        factor = -factor
    return a // factor, b // factor, c // factor


def line_intersection(
    first: tuple[int, int, int], second: tuple[int, int, int]
) -> tuple[float, float] | None:
    a, b, c = first
    d, e, f = second
    determinant = a * e - b * d
    if determinant == 0:
        return None
    return (b * f - c * e) / determinant, (c * d - a * f) / determinant


def segment_intersection(a: Point, b: Point, c: Point, d: Point) -> list[tuple[float, float]]:
    """Return no points, a single point, or the endpoints of the overlap."""
    if not segments_intersect(a, b, c, d):
        return []

    def coordinates(p: Point) -> tuple[float, float]:
        return float(p.x), float(p.y)

    if a == b:
        return [coordinates(a)]
    if c == d:
        return [coordinates(c)]
    if turn(a, b, c) == 0 and turn(a, b, d) == 0:
        left = max(min(a, b), min(c, d))
        right = min(max(a, b), max(c, d))
        return [coordinates(left)] if left == right else [coordinates(left), coordinates(right)]
    unique = line_intersection(line_through(a, b), line_through(c, d))
    assert unique is not None
    return [unique]
