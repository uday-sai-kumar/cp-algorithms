"""Exact empty-circle enumeration for small integer point sets."""

from collections.abc import Sequence
from itertools import combinations
from typing import NamedTuple

from .circles import CirclePoint, _circumcircle
from .points import Point, cross, difference, dot, turn


def delaunay_empty_circles(sites: Sequence[Point]) -> list[tuple[int, int, int]]:
    if any(max(abs(p.x), abs(p.y)) > 5000 for p in sites):
        raise ValueError("Delaunay coordinate exceeds 5000")
    if len(set(sites)) != len(sites):
        raise ValueError("duplicate sites")

    def incircle(a: Point, b: Point, c: Point, d: Point) -> int:
        u, v, w = difference(a, d), difference(b, d), difference(c, d)
        return dot(u, u) * cross(v, w) + dot(v, v) * cross(w, u) + dot(w, w) * cross(u, v)

    faces = []
    for a, b, c in combinations(range(len(sites)), 3):
        winding = turn(sites[a], sites[b], sites[c])
        if winding == 0:
            continue
        if winding < 0:
            b, c = c, b
        tied = False
        for d, site in enumerate(sites):
            if d in (a, b, c):
                continue
            sign = incircle(sites[a], sites[b], sites[c], site)
            if sign > 0:
                break
            tied |= sign == 0
        else:
            if tied:
                raise ValueError("four sites lie on an empty circumcircle")
            faces.append((a, b, c))
    return faces


class VoronoiRay(NamedTuple):
    origin: CirclePoint
    direction: CirclePoint


class VoronoiDual(NamedTuple):
    segments: list[tuple[CirclePoint, CirclePoint]]
    rays: list[VoronoiRay]


def voronoi_dual(sites: Sequence[Point]) -> VoronoiDual:
    faces = delaunay_empty_circles(sites)
    if not faces:
        raise ValueError("dual requires at least three noncollinear sites")
    pending = {}
    segments = []
    for a, b, c in faces:
        center = _circumcircle(*(CirclePoint(*sites[i]) for i in (a, b, c))).center
        for u, v in ((a, b), (b, c), (c, a)):
            key = min(u, v), max(u, v)
            if key in pending:
                _, other = pending.pop(key)
                segments.append((other, center))
            else:
                pending[key] = difference(sites[v], sites[u]), center
    rays = [VoronoiRay(center, CirclePoint(edge.y, -edge.x)) for edge, center in pending.values()]
    return VoronoiDual(segments, rays)
