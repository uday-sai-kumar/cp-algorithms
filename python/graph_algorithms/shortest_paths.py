"""Weighted adjacency lists and directed edge-list shortest paths."""

from collections import deque
from collections.abc import Sequence
from heapq import heappop, heappush
from typing import NamedTuple

WeightedGraph = Sequence[Sequence[tuple[int, int]]]
WeightedEdge = tuple[int, int, int]


def dijkstra(graph: WeightedGraph, source: int) -> list[int | None]:
    """Minimize distance from source with nonnegative arc weights."""
    if not 0 <= source < len(graph):
        raise IndexError("source is outside the graph")
    distance: list[int | None] = [None] * len(graph)
    distance[source] = 0
    ready = [(0, source)]
    while ready:
        current, vertex = heappop(ready)
        if current != distance[vertex]:
            continue
        for neighbor, weight in graph[vertex]:
            if weight < 0:
                raise ValueError("Dijkstra requires nonnegative weights")
            candidate = current + weight
            old = distance[neighbor]
            if old is None or candidate < old:
                distance[neighbor] = candidate
                heappush(ready, (candidate, neighbor))
    return distance


def dijkstra_dense(graph: WeightedGraph, source: int) -> list[int | None]:
    """Dense Dijkstra with a linear scan for the next vertex."""
    n = len(graph)
    if not 0 <= source < n:
        raise IndexError("source is outside the graph")
    distance: list[int | None] = [None] * n
    settled = [False] * n
    distance[source] = 0
    while True:
        vertex = None
        for candidate, weight in enumerate(distance):
            if not settled[candidate] and weight is not None:
                if vertex is None or weight < distance[vertex]:
                    vertex = candidate
        if vertex is None:
            return distance
        settled[vertex] = True
        for neighbor, weight in graph[vertex]:
            if weight < 0:
                raise ValueError("Dijkstra requires nonnegative weights")
            candidate = distance[vertex] + weight
            if distance[neighbor] is None or candidate < distance[neighbor]:
                distance[neighbor] = candidate


def desopo_pape(graph: WeightedGraph, source: int) -> list[int | None]:
    """Label-correcting shortest paths with different queue ends for new and old vertices."""
    if not 0 <= source < len(graph):
        raise IndexError("source is outside the graph")
    unseen, queued, processed = range(3)
    state = [unseen] * len(graph)
    length = [0] * len(graph)
    distance: list[int | None] = [None] * len(graph)
    distance[source] = 0
    state[source] = queued
    ready = deque([source])
    while ready:
        vertex = ready.popleft()
        state[vertex] = processed
        for neighbor, weight in graph[vertex]:
            candidate = distance[vertex] + weight
            if distance[neighbor] is not None and candidate >= distance[neighbor]:
                continue
            steps = length[vertex] + 1
            if steps >= len(graph):
                raise ValueError("reachable negative cycle")
            length[neighbor] = steps
            distance[neighbor] = candidate
            if state[neighbor] == unseen:
                ready.append(neighbor)
            if state[neighbor] == processed:
                ready.appendleft(neighbor)
            state[neighbor] = queued
    return distance


def zero_one_bfs(graph: WeightedGraph, source: int) -> list[int]:
    """Return shortest distances for weights zero and one, or -1 if unreachable."""
    if not 0 <= source < len(graph):
        raise IndexError("source is outside the graph")
    distance = [-1] * len(graph)
    distance[source] = 0
    ready = deque([(0, source)])
    while ready:
        current, vertex = ready.popleft()
        if current != distance[vertex]:
            continue
        for neighbor, weight in graph[vertex]:
            if weight not in (0, 1):
                raise ValueError("0-1 BFS requires weights zero or one")
            candidate = current + weight
            if distance[neighbor] != -1 and candidate >= distance[neighbor]:
                continue
            distance[neighbor] = candidate
            if weight == 0:
                ready.appendleft((candidate, neighbor))
            else:
                ready.append((candidate, neighbor))
    return distance


class BellmanFordResult(NamedTuple):
    distance: list[int | None]
    negative_infinite: list[bool]


def bellman_ford(n: int, edges: Sequence[WeightedEdge], source: int) -> BellmanFordResult:
    """Find finite distances and flag vertices downstream of reachable negative cycles."""
    if n < 0:
        raise ValueError("negative vertex count")
    if not 0 <= source < n:
        raise IndexError("source is outside the graph")
    graph = [[] for _ in range(n)]
    for a, b, _ in edges:
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("edge endpoint is outside the graph")
        graph[a].append(b)

    distance: list[int | None] = [None] * n
    distance[source] = 0
    for _ in range(n - 1):
        changed = False
        for a, b, weight in edges:
            start, old = distance[a], distance[b]
            if start is not None and (old is None or start + weight < old):
                distance[b] = start + weight
                changed = True
        if not changed:
            break

    negative = [False] * n
    queue = []
    for a, b, weight in edges:
        start, old = distance[a], distance[b]
        if start is not None and not negative[b] and (old is None or start + weight < old):
            negative[b] = True
            queue.append(b)
    for vertex in queue:
        distance[vertex] = None
        for neighbor in graph[vertex]:
            if not negative[neighbor]:
                negative[neighbor] = True
                queue.append(neighbor)
    return BellmanFordResult(distance, negative)


class FloydWarshallResult(NamedTuple):
    distance: list[list[int | None]]
    negative_infinite: list[list[bool]]


def floyd_warshall(n: int, edges: Sequence[WeightedEdge]) -> FloydWarshallResult:
    """Find all-pairs distances and flag pairs whose walks can use a negative cycle."""
    if n < 0:
        raise ValueError("negative vertex count")
    distance: list[list[int | None]] = [[None] * n for _ in range(n)]
    for vertex in range(n):
        distance[vertex][vertex] = 0
    for a, b, weight in edges:
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("edge endpoint is outside the graph")
        old = distance[a][b]
        if old is None or weight < old:
            distance[a][b] = weight
    for pivot in range(n):
        for row in distance:
            if row[pivot] is None:
                continue
            for b, end in enumerate(distance[pivot]):
                if end is None:
                    continue
                candidate = row[pivot] + end
                if row[b] is None or candidate < row[b]:
                    row[b] = candidate

    negative = [[False] * n for _ in range(n)]
    for pivot in range(n):
        if distance[pivot][pivot] >= 0:
            continue
        for a in range(n):
            if distance[a][pivot] is not None:
                for b in range(n):
                    if distance[pivot][b] is not None:
                        negative[a][b] = True
    for a in range(n):
        for b in range(n):
            if negative[a][b]:
                distance[a][b] = None
    return FloydWarshallResult(distance, negative)


def negative_cycle_edges(n: int, edges: Sequence[WeightedEdge]) -> list[int] | None:
    """Return edge IDs of one negative cycle anywhere in a directed graph."""
    if n < 0:
        raise ValueError("negative vertex count")
    for a, b, _ in edges:
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("edge endpoint is outside the graph")
    distance = [0] * n
    predecessor = [-1] * n
    updated = -1
    for _ in range(n):
        updated = -1
        for edge, (a, b, weight) in enumerate(edges):
            candidate = distance[a] + weight
            if candidate < distance[b]:
                distance[b] = candidate
                predecessor[b] = edge
                updated = b
        if updated == -1:
            return None
    if updated == -1:
        return None
    for _ in range(n):
        updated = edges[predecessor[updated]][0]
    cycle = [predecessor[updated]]
    vertex = edges[cycle[-1]][0]
    while vertex != updated:
        cycle.append(predecessor[vertex])
        vertex = edges[cycle[-1]][0]
    cycle.reverse()
    return cycle
