"""Integrate the union of triangles over slabs with fixed vertical edge order."""

from collections.abc import Iterable
from itertools import combinations

from .points import Point, segment_intersection, turn

Triangle = tuple[Point, Point, Point]


def triangle_union_area(triangles: Iterable[Triangle]) -> float:
    boundaries = []
    cuts = set()
    for triangle in triangles:
        if any(max(abs(p.x), abs(p.y)) > 2000 for p in triangle):
            raise ValueError("triangle coordinate exceeds 2000")
        if turn(*triangle) == 0:
            continue
        cuts.update(p.x for p in triangle)
        boundaries.append([tuple(sorted((a, b))) for a, b in zip(triangle, triangle[1:] + triangle[:1])])
    edges = [edge for triangle in boundaries for edge in triangle]
    for (a, b), (c, d) in combinations(edges, 2):
        cuts.update(x for x, _ in segment_intersection(a, b, c, d))
    xs = sorted(cuts)
    area = 0.0
    for left, right in zip(xs, xs[1:]):
        center = (left + right) / 2
        spans = []
        for boundary in boundaries:
            hits = [a.y + (center - a.x) * (b.y - a.y) / (b.x - a.x)
                    for a, b in boundary if a.x < center < b.x]
            if len(hits) == 2:
                spans.append((min(hits), max(hits)))
        if not spans:
            continue
        spans.sort()
        bottom, top = spans[0]
        height = 0.0
        for start, stop in spans:
            if start > top:
                height += top - bottom
                bottom = start
            top = max(top, stop)
        area += (height + top - bottom) * (right - left)
    return area
