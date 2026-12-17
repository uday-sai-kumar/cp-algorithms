"""Euler traversal of an undirected multigraph."""

from collections.abc import Sequence


def undirected_euler_trail(
    n: int, edges: Sequence[tuple[int, int]]
) -> list[int] | None:
    """Use each edge once. Return None if the odd degrees or components prevent it."""
    if n < 0:
        raise ValueError("negative vertex count")
    graph = [[] for _ in range(n)]
    for edge, (a, b) in enumerate(edges):
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("edge endpoint is outside the graph")
        graph[a].append((b, edge))
        graph[b].append((a, edge))
    if n == 0:
        return []

    odd = [i for i, row in enumerate(graph) if len(row) % 2]
    if len(odd) not in (0, 2):
        return None
    start = odd[-1] if odd else next((i for i in reversed(range(n)) if graph[i]), 0)

    used = [False] * len(edges)
    cursor = [0] * n
    stack = [start]
    trail = []
    while stack:
        vertex = stack[-1]
        row = graph[vertex]
        while cursor[vertex] < len(row) and used[row[cursor[vertex]][1]]:
            cursor[vertex] += 1
        if cursor[vertex] == len(row):
            trail.append(stack.pop())
        else:
            neighbor, edge = row[cursor[vertex]]
            cursor[vertex] += 1
            used[edge] = True
            stack.append(neighbor)
    if len(trail) != len(edges) + 1:
        return None
    trail.reverse()
    return trail
