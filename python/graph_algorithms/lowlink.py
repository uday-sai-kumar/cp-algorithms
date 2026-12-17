"""Iterative low-link analysis of undirected multigraphs."""

from collections.abc import Sequence
from typing import NamedTuple


class LowlinkResult(NamedTuple):
    bridge_ids: list[int]
    cut_vertices: list[int]


def bridges_and_cut_vertices(
    n: int, edges: Sequence[tuple[int, int]]
) -> LowlinkResult:
    """Return bridges by edge position and articulation vertices by vertex ID."""
    if n < 0:
        raise ValueError("negative vertex count")
    graph = [[] for _ in range(n)]
    for edge, (a, b) in enumerate(edges):
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("edge endpoint is outside the graph")
        graph[a].append((b, edge))
        graph[b].append((a, edge))

    entered = [-1] * n
    low = [0] * n
    parent = [-1] * n
    parent_edge = [-1] * n
    children = [0] * n
    cursor = [0] * n
    cut = [False] * n
    bridges = []
    timer = 0

    for root in range(n):
        if entered[root] != -1:
            continue
        entered[root] = low[root] = timer
        timer += 1
        stack = [root]
        while stack:
            vertex = stack[-1]
            if cursor[vertex] < len(graph[vertex]):
                neighbor, edge = graph[vertex][cursor[vertex]]
                cursor[vertex] += 1
                if edge == parent_edge[vertex]:
                    continue
                if entered[neighbor] != -1:
                    low[vertex] = min(low[vertex], entered[neighbor])
                else:
                    children[vertex] += 1
                    parent[neighbor] = vertex
                    parent_edge[neighbor] = edge
                    entered[neighbor] = low[neighbor] = timer
                    timer += 1
                    stack.append(neighbor)
                continue

            stack.pop()
            up = parent[vertex]
            if up == -1:
                cut[vertex] = children[vertex] > 1
                continue
            if low[vertex] > entered[up]:
                bridges.append(parent_edge[vertex])
            if parent[up] != -1 and low[vertex] >= entered[up]:
                cut[up] = True
            low[up] = min(low[up], low[vertex])

    return LowlinkResult(bridges, [vertex for vertex, yes in enumerate(cut) if yes])


def strong_orientation(
    n: int, edges: Sequence[tuple[int, int]]
) -> list[tuple[int, int]] | None:
    """Orient each edge in input order, or return None if a strong orientation is impossible."""
    if bridges_and_cut_vertices(n, edges).bridge_ids:
        return None
    if n == 0:
        return []
    graph = [[] for _ in range(n)]
    for edge, (a, b) in enumerate(edges):
        graph[a].append((b, edge))
        graph[b].append((a, edge))
    direction = [(-1, -1)] * len(edges)
    seen = [False] * n
    seen[0] = True
    reached = 1
    stack = [(0, iter(graph[0]))]
    while stack:
        vertex, row = stack[-1]
        item = next(row, None)
        if item is None:
            stack.pop()
            continue
        neighbor, edge = item
        if direction[edge][0] != -1:
            continue
        direction[edge] = (vertex, neighbor)
        if not seen[neighbor]:
            seen[neighbor] = True
            reached += 1
            stack.append((neighbor, iter(graph[neighbor])))
    return direction if reached == n else None
