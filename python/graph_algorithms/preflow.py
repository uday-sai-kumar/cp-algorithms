"""FIFO and highest-label push-relabel maximum flow."""

from collections import deque
from collections.abc import Sequence

CapacityEdge = tuple[int, int, int]


class _ResidualNetwork:
    def __init__(self, n: int, edges: Sequence[CapacityEdge], source: int, sink: int):
        if not (0 <= source < n and 0 <= sink < n) or source == sink:
            raise ValueError("invalid flow vertices")
        self.outgoing: list[list[int]] = [[] for _ in range(n)]
        self.to: list[int] = []
        self.available: list[int] = []
        self.capacity_bound = 0
        for a, b, cap in edges:
            if not (0 <= a < n and 0 <= b < n) or cap < 0:
                raise ValueError("invalid directed capacity edge")
            if a == b or cap == 0:
                continue
            self.capacity_bound += cap
            index = len(self.to)
            self.to.extend((b, a))
            self.available.extend((cap, 0))
            self.outgoing[a].append(index)
            self.outgoing[b].append(index ^ 1)

    def push(self, edge: int, amount: int) -> None:
        self.available[edge] -= amount
        self.available[edge ^ 1] += amount


def _push_relabel(
    n: int, edges: Sequence[CapacityEdge], source: int, sink: int, highest_label: bool
) -> int:
    residual = _ResidualNetwork(n, edges, source, sink)
    height, cursor, excess = [0] * n, [0] * n, [0] * n
    fifo: deque[int] = deque()
    buckets: list[list[int]] = [[] for _ in range(2 * n + 1)] if highest_label else []
    highest = active = 0

    def activate(vertex: int) -> None:
        nonlocal highest, active
        if vertex in (source, sink):
            return
        active += 1
        if highest_label:
            buckets[height[vertex]].append(vertex)
            highest = max(highest, height[vertex])
        else:
            fifo.append(vertex)

    def push(vertex: int, edge: int, amount: int) -> None:
        neighbor = residual.to[edge]
        if excess[neighbor] == 0:
            activate(neighbor)
        residual.push(edge, amount)
        excess[vertex] -= amount
        excess[neighbor] += amount

    height[source] = n
    for edge in residual.outgoing[source]:
        if residual.available[edge]:
            push(source, edge, residual.available[edge])

    while active:
        if highest_label:
            while not buckets[highest]:
                highest -= 1
            vertex = buckets[highest].pop()
        else:
            vertex = fifo.popleft()
        active -= 1
        adjacent = residual.outgoing[vertex]
        while excess[vertex]:
            if cursor[vertex] == len(adjacent):
                height[vertex] = 1 + min(height[residual.to[e]]
                                         for e in adjacent if residual.available[e])
                cursor[vertex] = 0
            else:
                edge = adjacent[cursor[vertex]]
                if residual.available[edge] and height[vertex] == height[residual.to[edge]] + 1:
                    push(vertex, edge, min(excess[vertex], residual.available[edge]))
                else:
                    cursor[vertex] += 1
    return excess[sink]


def push_relabel_flow(n: int, edges: Sequence[CapacityEdge], source: int, sink: int) -> int:
    return _push_relabel(n, edges, source, sink, False)


def highest_label_flow(n: int, edges: Sequence[CapacityEdge], source: int, sink: int) -> int:
    return _push_relabel(n, edges, source, sink, True)
