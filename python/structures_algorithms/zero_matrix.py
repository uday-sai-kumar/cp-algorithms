"""Largest all-zero rectangle via one histogram per row."""

from collections.abc import Sequence
from typing import NamedTuple


class ZeroRectangle(NamedTuple):
    area: int
    top: int
    left: int
    bottom: int
    right: int


def largest_zero_rectangle(grid: Sequence[Sequence[int]]) -> ZeroRectangle:
    height = len(grid)
    width = len(grid[0]) if height else 0
    heights = [0] * width
    best = ZeroRectangle(0, 0, 0, 0, 0)
    for row, cells in enumerate(grid):
        if len(cells) != width:
            raise ValueError("expected rectangular grid")
        for col, cell in enumerate(cells):
            if cell not in (0, 1):
                raise ValueError("expected binary cells")
            heights[col] = heights[col] + 1 if cell == 0 else 0

        stack: list[int] = []
        for right in range(width + 1):
            current = heights[right] if right < width else 0
            while stack and heights[stack[-1]] > current:
                rectangle_height = heights[stack.pop()]
                left = stack[-1] + 1 if stack else 0
                area = (right - left) * rectangle_height
                if area > best.area:
                    best = ZeroRectangle(area, row + 1 - rectangle_height,
                                         left, row + 1, right)
            if right < width:
                stack.append(right)
    return best
