"""Iterative low-link analysis of undirected multigraphs."""

from collections.abc import Sequence
from typing import NamedTuple


class LowlinkResult(NamedTuple):
    bridge_ids: list[int]
    cut_vertices: list[int]


def _edge_adjacency(n: int, edges: Sequence[tuple[int, int]]) -> list[list[tuple[int, int]]]:
    if n < 0:
        raise ValueError("negative vertex count")
    graph = [[] for _ in range(n)]
    for edge, (a, b) in enumerate(edges):
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("edge endpoint is outside the graph")
        graph[a].append((b, edge))
        graph[b].append((a, edge))
    return graph


# docs:begin lowlink-iterative
def bridges_and_cut_vertices(
    n: int, edges: Sequence[tuple[int, int]]
) -> LowlinkResult:
    """Return bridges by edge position and articulation vertices by vertex ID."""
    graph = _edge_adjacency(n, edges)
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
# docs:end lowlink-iterative


# docs:begin lowlink-recursive
def bridges_and_cut_vertices_recursive(
    n: int, edges: Sequence[tuple[int, int]]
) -> LowlinkResult:
    """Return bridge IDs and articulation vertices using recursive DFS."""
    graph = _edge_adjacency(n, edges)
    entered = [-1] * n
    cut = [False] * n
    bridges = []
    timer = 0

    def visit(vertex: int, parent_edge: int) -> int:
        nonlocal timer
        entered[vertex] = low = timer
        timer += 1
        children = 0
        for neighbor, edge in graph[vertex]:
            if edge == parent_edge:
                continue
            if entered[neighbor] != -1:
                low = min(low, entered[neighbor])
                continue
            children += 1
            child_low = visit(neighbor, edge)
            if child_low > entered[vertex]:
                bridges.append(edge)
            if parent_edge != -1 and child_low >= entered[vertex]:
                cut[vertex] = True
            low = min(low, child_low)
        if parent_edge == -1:
            cut[vertex] = children > 1
        return low

    for root in range(n):
        if entered[root] == -1:
            visit(root, -1)
    return LowlinkResult(bridges, [vertex for vertex, yes in enumerate(cut) if yes])
# docs:end lowlink-recursive


# docs:begin strong-orientation-iterative
def strong_orientation(
    n: int, edges: Sequence[tuple[int, int]]
) -> list[tuple[int, int]] | None:
    """Orient each edge in input order, or return None if a strong orientation is impossible."""
    if bridges_and_cut_vertices(n, edges).bridge_ids:
        return None
    if n == 0:
        return []
    graph = _edge_adjacency(n, edges)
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
# docs:end strong-orientation-iterative


# docs:begin strong-orientation-recursive
def strong_orientation_recursive(
    n: int, edges: Sequence[tuple[int, int]]
) -> list[tuple[int, int]] | None:
    """Orient a connected bridgeless graph using recursive DFS."""
    if bridges_and_cut_vertices_recursive(n, edges).bridge_ids:
        return None
    if n == 0:
        return []
    graph = _edge_adjacency(n, edges)
    direction = [(-1, -1)] * len(edges)
    seen = [False] * n
    reached = 0

    def visit(vertex: int) -> None:
        nonlocal reached
        seen[vertex] = True
        reached += 1
        for neighbor, edge in graph[vertex]:
            if direction[edge][0] == -1:
                direction[edge] = (vertex, neighbor)
                if not seen[neighbor]:
                    visit(neighbor)

    visit(0)
    return direction if reached == n else None
# docs:end strong-orientation-recursive
