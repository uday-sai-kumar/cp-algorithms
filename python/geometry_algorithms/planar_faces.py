"""Enumerate left-face walks of a connected straight-line planar embedding."""

from collections.abc import Iterable, Sequence
from functools import cmp_to_key

from .points import Point, cross, difference


def planar_face_walks(points: Sequence[Point],
                      edges: Iterable[tuple[int, int]]) -> list[list[int]]:
    if not points:
        return []
    around: list[list[int]] = [[] for _ in points]
    destination = []
    for a, b in edges:
        if not (0 <= a < len(points) and 0 <= b < len(points)) or a == b or points[a] == points[b]:
            raise ValueError("expected edges between distinct embedded vertices")
        around[a].append(len(destination))
        destination.append(b)
        around[b].append(len(destination))
        destination.append(a)
    if not destination:
        return [[0]]

    def half(edge: Point) -> bool:
        return edge.y < 0 or (edge.y == 0 and edge.x < 0)

    def compare(a: Point, b: Point) -> int:
        if half(a) != half(b):
            return 1 if half(a) else -1
        sign = cross(a, b)
        return (sign < 0) - (sign > 0)

    next_edge = [0] * len(destination)
    for v, outgoing in enumerate(around):
        rays = {i: difference(points[destination[i]], points[v]) for i in outgoing}
        outgoing.sort(key=cmp_to_key(lambda a, b: compare(rays[a], rays[b])))
        for i, edge in enumerate(outgoing):
            next_edge[edge ^ 1] = outgoing[i - 1]

    faces = []
    used = bytearray(len(destination))
    for start, visited in enumerate(used):
        if visited:
            continue
        boundary = []
        edge = start
        while not used[edge]:
            used[edge] = 1
            boundary.append(destination[edge ^ 1])
            edge = next_edge[edge]
        faces.append(boundary)
    return faces
