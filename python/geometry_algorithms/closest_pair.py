"""Divide and conquer on x, then merge the halves in y order."""

from collections.abc import Iterable
from heapq import merge
from math import inf

from .points import Point, difference, dot


def closest_pair_squared(values: Iterable[Point]) -> int | None:
    points = sorted(values)
    if len(points) < 2:
        return None

    def by_y(p: Point) -> tuple[int, int]:
        return p.y, p.x

    def search(left: int, right: int) -> int | float:
        if right - left <= 3:
            best = inf
            for i in range(left, right):
                for j in range(left, i):
                    delta = difference(points[i], points[j])
                    best = min(best, dot(delta, delta))
            points[left:right] = sorted(points[left:right], key=by_y)
            return best

        middle = (left + right) // 2
        split_x = points[middle].x
        best = min(search(left, middle), search(middle, right))
        points[left:right] = list(merge(points[left:middle], points[middle:right], key=by_y))
        strip = []
        for index in range(left, right):
            p = points[index]
            if (p.x - split_x) ** 2 >= best:
                continue
            for q in reversed(strip):
                delta = difference(p, q)
                if delta.y * delta.y >= best:
                    break
                best = min(best, dot(delta, delta))
            strip.append(p)
        return best

    return int(search(0, len(points)))
