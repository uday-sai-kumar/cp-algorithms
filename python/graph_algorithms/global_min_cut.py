"""Dense Stoer-Wagner minimum cut for undirected weighted graphs."""

from collections.abc import Sequence
from typing import NamedTuple


class GlobalMinCut(NamedTuple):
    weight: int
    side: list[int]


def stoer_wagner_min_cut(
    n: int, edges: Sequence[tuple[int, int, int]]
) -> GlobalMinCut | None:
    """Return a minimum-cut weight and one side, or None if n < 2."""
    if n < 0:
        raise ValueError("negative vertex count")
    weight = [[0] * n for _ in range(n)]
    for a, b, capacity in edges:
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("edge endpoint is outside the graph")
        if capacity < 0:
            raise ValueError("negative capacity")
        if a != b:
            weight[a][b] += capacity
            weight[b][a] = weight[a][b]
    if n < 2:
        return None

    active = list(range(n))
    groups = [[vertex] for vertex in active]
    best = None
    while len(active) > 1:
        connection = [0] * n
        added = [False] * n
        previous = -1
        for step in range(len(active)):
            vertex = max((v for v in active if not added[v]), key=connection.__getitem__)
            if step + 1 == len(active):
                if best is None or connection[vertex] < best.weight:
                    best = GlobalMinCut(connection[vertex], groups[vertex].copy())
                for other in active:
                    if other not in (previous, vertex):
                        weight[previous][other] += weight[vertex][other]
                        weight[other][previous] = weight[previous][other]
                groups[previous].extend(groups[vertex])
                active.remove(vertex)
                break
            added[vertex] = True
            previous = vertex
            for other in active:
                if not added[other]:
                    connection[other] += weight[vertex][other]
    return best
