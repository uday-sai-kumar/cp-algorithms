"""Search and component enumeration for zero-based adjacency lists."""

from collections import deque
from collections.abc import Sequence


def bfs(graph: Sequence[Sequence[int]], source: int) -> list[int]:
    """Return minimum edge counts from source, using -1 for unreachable vertices."""
    if not 0 <= source < len(graph):
        raise IndexError("source is outside the graph")
    distance = [-1] * len(graph)
    distance[source] = 0
    ready = deque([source])
    while ready:
        vertex = ready.popleft()
        for neighbor in graph[vertex]:
            if distance[neighbor] == -1:
                distance[neighbor] = distance[vertex] + 1
                ready.append(neighbor)
    return distance


def dfs_iterative(graph: Sequence[Sequence[int]], source: int) -> list[int]:
    """Return DFS preorder in adjacency order without Python recursion."""
    if not 0 <= source < len(graph):
        raise IndexError("source is outside the graph")
    seen = [False] * len(graph)
    seen[source] = True
    order = [source]
    frames = [iter(graph[source])]
    while frames:
        neighbor = next(frames[-1], None)
        if neighbor is None:
            frames.pop()
        elif not seen[neighbor]:
            seen[neighbor] = True
            order.append(neighbor)
            frames.append(iter(graph[neighbor]))
    return order


def dfs_recursive(graph: Sequence[Sequence[int]], source: int) -> list[int]:
    """Return DFS preorder. Prefer dfs_iterative on deep graphs."""
    if not 0 <= source < len(graph):
        raise IndexError("source is outside the graph")
    seen = [False] * len(graph)
    order = []

    def visit(vertex: int) -> None:
        seen[vertex] = True
        order.append(vertex)
        for neighbor in graph[vertex]:
            if not seen[neighbor]:
                visit(neighbor)

    visit(source)
    return order


def connected_components(graph: Sequence[Sequence[int]]) -> list[list[int]]:
    """Partition an undirected graph, including its isolated vertices."""
    seen = [False] * len(graph)
    groups = []
    for root in range(len(graph)):
        if seen[root]:
            continue
        group = [root]
        seen[root] = True
        for vertex in group:
            for neighbor in graph[vertex]:
                if not seen[neighbor]:
                    seen[neighbor] = True
                    group.append(neighbor)
        groups.append(group)
    return groups


def bipartite_coloring(graph: Sequence[Sequence[int]]) -> list[int] | None:
    """Two-color every component of an undirected graph, or return None."""
    color = [-1] * len(graph)
    for root in range(len(graph)):
        if color[root] != -1:
            continue
        color[root] = 0
        queue = [root]
        for vertex in queue:
            for neighbor in graph[vertex]:
                if color[neighbor] == color[vertex]:
                    return None
                if color[neighbor] == -1:
                    color[neighbor] = 1 - color[vertex]
                    queue.append(neighbor)
    return color
