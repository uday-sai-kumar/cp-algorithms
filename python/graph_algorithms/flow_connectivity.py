"""Undirected edge and vertex connectivity by max-flow reductions."""

from collections.abc import Sequence

from .flow import Dinic


def _check_edges(n: int, edges: Sequence[tuple[int, int]]) -> None:
    if n < 0 or any(not (0 <= a < n and 0 <= b < n) for a, b in edges):
        raise ValueError("invalid vertex count or endpoint")


def edge_connectivity(n: int, edges: Sequence[tuple[int, int]]) -> int:
    _check_edges(n, edges)
    best = sum((a == 0) != (b == 0) for a, b in edges)
    for sink in range(1, n):
        if not best:
            break
        network = Dinic(n)
        for a, b in edges:
            if a != b:
                network.add_edge(a, b, 1)
                network.add_edge(b, a, 1)
        best = network.max_flow(0, sink, best)
    return best


def vertex_connectivity(n: int, edges: Sequence[tuple[int, int]]) -> int:
    _check_edges(n, edges)
    adjacent: list[set[int]] = [set() for _ in range(n)]
    for a, b in edges:
        if a != b:
            adjacent[a].add(b)
            adjacent[b].add(a)
    best = max(0, n - 1)
    for s in range(n):
        for t in range(s + 1, n):
            if not best:
                return 0
            if t in adjacent[s]:
                continue
            network = Dinic(2 * n)
            for u, neighbors in enumerate(adjacent):
                network.add_edge(2 * u, 2 * u + 1, 1)
                for v in neighbors:
                    network.add_edge(2 * u + 1, 2 * v, n)
            best = network.max_flow(2 * s + 1, 2 * t, best)
    return best
