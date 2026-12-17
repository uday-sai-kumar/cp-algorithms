"""Prim, Kruskal, and the next distinct spanning tree."""

from collections.abc import Sequence
from heapq import heappop, heappush
from typing import NamedTuple


class SpanningForest(NamedTuple):
    total_weight: int
    edge_ids: list[int]
    components: int


def _kruskal(n: int, edges: Sequence[tuple[int, int, int]],
             order: Sequence[int], excluded: int = -1) -> SpanningForest:
    if n < 0:
        raise ValueError("negative vertex count")
    parent = list(range(n))
    size = [1] * n

    def find(vertex: int) -> int:
        if not 0 <= vertex < n:
            raise IndexError("edge endpoint is outside the graph")
        root = parent[vertex]
        while root != parent[root]:
            parent[root] = parent[parent[root]]
            root = parent[root]
        parent[vertex] = root
        return root

    weight_sum = 0
    chosen = []
    for edge in order:
        if edge == excluded:
            continue
        a, b, weight = edges[edge]
        a, b = find(a), find(b)
        if a == b:
            continue
        if size[a] < size[b]:
            a, b = b, a
        parent[b] = a
        size[a] += size[b]
        weight_sum += weight
        chosen.append(edge)
    return SpanningForest(weight_sum, chosen, n - len(chosen))


def kruskal_forest(n: int, edges: Sequence[tuple[int, int, int]]) -> SpanningForest:
    """Return a minimum spanning forest for undirected (a, b, weight) edges."""
    order = sorted(range(len(edges)), key=lambda i: edges[i][2])
    return _kruskal(n, edges, order)


def prim_forest(n: int, edges: Sequence[tuple[int, int, int]]) -> SpanningForest:
    """Grow a minimum-weight tree from each unvisited vertex."""
    if n < 0:
        raise ValueError("negative vertex count")
    graph = [[] for _ in range(n)]
    for index, (a, b, weight) in enumerate(edges):
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("edge endpoint is outside the graph")
        graph[a].append((weight, index, b))
        graph[b].append((weight, index, a))

    seen = [False] * n
    ready = []
    chosen = []
    weight_sum = components = 0

    def visit(vertex: int) -> None:
        seen[vertex] = True
        for weight, index, neighbor in graph[vertex]:
            if not seen[neighbor]:
                heappush(ready, (weight, index, neighbor))

    for root in range(n):
        if seen[root]:
            continue
        components += 1
        visit(root)
        while ready:
            weight, index, neighbor = heappop(ready)
            if not seen[neighbor]:
                weight_sum += weight
                chosen.append(index)
                visit(neighbor)
    return SpanningForest(weight_sum, chosen, components)


def second_best_mst_weight(n: int, edges: Sequence[tuple[int, int, int]]) -> int | None:
    """Return the cheapest spanning tree with a different edge set from Kruskal's."""
    order = sorted(range(len(edges)), key=lambda i: edges[i][2])
    first = _kruskal(n, edges, order)
    if first.components != 1:
        return None
    best = None
    for excluded in first.edge_ids:
        alternate = _kruskal(n, edges, order, excluded)
        if alternate.components == 1 and (best is None or alternate.total_weight < best):
            best = alternate.total_weight
    return best
