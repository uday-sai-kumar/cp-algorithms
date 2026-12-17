"""Divide and conquer on x, then merge the halves in y order."""

from collections.abc import Iterable
from dataclasses import dataclass
from heapq import merge
from math import inf

from .points import Point, difference, dot


def _by_y(point: Point) -> tuple[int, int]:
    return point.y, point.x


def _base_case(points: list[Point], left: int, right: int) -> int | float:
    best = inf
    for i in range(left, right):
        for j in range(left, i):
            delta = difference(points[i], points[j])
            best = min(best, dot(delta, delta))
    points[left:right] = sorted(points[left:right], key=_by_y)
    return best


def _combine(points: list[Point], left: int, middle: int, right: int,
             split_x: int, best: int | float) -> int | float:
    points[left:right] = list(merge(points[left:middle], points[middle:right], key=_by_y))
    strip = []
    for index in range(left, right):
        point = points[index]
        if (point.x - split_x) ** 2 >= best:
            continue
        for other in reversed(strip):
            delta = difference(point, other)
            if delta.y * delta.y >= best:
                break
            best = min(best, dot(delta, delta))
        strip.append(point)
    return best


# docs:begin closest-pair-recursive
def closest_pair_squared(values: Iterable[Point]) -> int | None:
    points = sorted(values)
    if len(points) < 2:
        return None

    def search(left: int, right: int) -> int | float:
        if right - left <= 3:
            return _base_case(points, left, right)
        middle = (left + right) // 2
        split_x = points[middle].x
        best = min(search(left, middle), search(middle, right))
        return _combine(points, left, middle, right, split_x, best)

    return int(search(0, len(points)))
# docs:end closest-pair-recursive


# docs:begin closest-pair-iterative
@dataclass
class _Frame:
    left: int
    right: int
    middle: int | None = None
    split_x: int = 0
    left_best: int | float | None = None


def closest_pair_squared_iterative(values: Iterable[Point]) -> int | None:
    points = sorted(values)
    if len(points) < 2:
        return None
    stack = [_Frame(0, len(points))]
    finished: int | float = inf
    while stack:
        frame = stack[-1]
        if frame.right - frame.left <= 3:
            finished = _base_case(points, frame.left, frame.right)
            stack.pop()
        elif frame.middle is None:
            frame.middle = (frame.left + frame.right) // 2
            frame.split_x = points[frame.middle].x
            stack.append(_Frame(frame.left, frame.middle))
        elif frame.left_best is None:
            frame.left_best = finished
            stack.append(_Frame(frame.middle, frame.right))
        else:
            finished = _combine(points, frame.left, frame.middle, frame.right,
                                frame.split_x, min(frame.left_best, finished))
            stack.pop()
    return int(finished)
# docs:end closest-pair-iterative
