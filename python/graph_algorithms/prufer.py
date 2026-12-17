"""Encode and decode labeled trees with Prüfer sequences."""

from collections.abc import Sequence
from heapq import heapify, heappop, heappush


def prufer_encode(n: int, edges: Sequence[tuple[int, int]]) -> list[int]:
    """Encode a tree with labels from zero to n - 1, for n >= 2."""
    if n < 2 or len(edges) != n - 1:
        raise ValueError("expected a tree on at least two vertices")
    graph = [[] for _ in range(n)]
    for a, b in edges:
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("edge endpoint is outside the tree")
        graph[a].append(b)
        graph[b].append(a)

    # The largest label survives until the last two vertices.
    parent = [-1] * n
    parent[n - 1] = n - 1
    order = [n - 1]
    for vertex in order:
        for neighbor in graph[vertex]:
            if parent[neighbor] == -1:
                parent[neighbor] = vertex
                order.append(neighbor)
    if len(order) != n:
        raise ValueError("tree must be connected")

    degree = [len(row) for row in graph]
    leaves = [v for v, count in enumerate(degree) if count == 1]
    heapify(leaves)
    code = []
    for _ in range(n - 2):
        neighbor = parent[heappop(leaves)]
        code.append(neighbor)
        degree[neighbor] -= 1
        if degree[neighbor] == 1:
            heappush(leaves, neighbor)
    return code


def prufer_decode(code: Sequence[int]) -> list[tuple[int, int]]:
    """Decode len(code) + 2 vertices, each labeled from zero."""
    n = len(code) + 2
    degree = [1] * n
    for vertex in code:
        if not 0 <= vertex < n:
            raise IndexError("code label is outside the tree")
        degree[vertex] += 1
    leaves = [v for v, count in enumerate(degree) if count == 1]
    heapify(leaves)
    edges = []
    for neighbor in code:
        edges.append((heappop(leaves), neighbor))
        degree[neighbor] -= 1
        if degree[neighbor] == 1:
            heappush(leaves, neighbor)
    edges.append((heappop(leaves), heappop(leaves)))
    return edges
