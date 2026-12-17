"""Dinic maximum flow and residual cut reachability."""

from collections.abc import Callable, Sequence


class Dinic:
    def __init__(self, vertices: int) -> None:
        if vertices < 0:
            raise ValueError("negative vertex count")
        self._adjacency = [[] for _ in range(vertices)]
        self._to: list[int] = []
        self._remaining: list[int] = []

    def _check_vertex(self, vertex: int) -> None:
        if not 0 <= vertex < len(self._adjacency):
            raise IndexError("vertex is outside the network")

    def add_edge(self, source: int, target: int, capacity: int) -> None:
        self._check_vertex(source)
        self._check_vertex(target)
        if capacity < 0:
            raise ValueError("negative capacity")
        forward = len(self._to)
        self._to.extend((target, source))
        self._remaining.extend((capacity, 0))
        self._adjacency[source].append(forward)
        self._adjacency[target].append(forward ^ 1)

    def _levels(self, source: int) -> list[int]:
        level = [-1] * len(self._adjacency)
        level[source] = 0
        queue = [source]
        for vertex in queue:
            for edge in self._adjacency[vertex]:
                neighbor = self._to[edge]
                if self._remaining[edge] > 0 and level[neighbor] == -1:
                    level[neighbor] = level[vertex] + 1
                    queue.append(neighbor)
        return level

    # docs:begin dinic-level-path-iterative
    def _augment(self, source: int, sink: int, limit: int, level: list[int],
                 cursor: list[int]) -> int:
        vertices = [source]
        path = []
        bottleneck = [limit]
        while vertices:
            vertex = vertices[-1]
            if vertex == sink:
                amount = bottleneck[-1]
                for edge in path:
                    self._remaining[edge] -= amount
                    self._remaining[edge ^ 1] += amount
                return amount

            row = self._adjacency[vertex]
            while cursor[vertex] < len(row):
                edge = row[cursor[vertex]]
                if self._remaining[edge] > 0 and level[self._to[edge]] == level[vertex] + 1:
                    break
                cursor[vertex] += 1
            if cursor[vertex] == len(row):
                level[vertex] = -1
                vertices.pop()
                bottleneck.pop()
                if path:
                    path.pop()
                    cursor[vertices[-1]] += 1
            else:
                edge = row[cursor[vertex]]
                path.append(edge)
                vertices.append(self._to[edge])
                bottleneck.append(min(bottleneck[-1], self._remaining[edge]))
        return 0
    # docs:end dinic-level-path-iterative

    # docs:begin dinic-level-path-recursive
    def _augment_recursive(self, vertex: int, sink: int, limit: int, level: list[int],
                           cursor: list[int]) -> int:
        if vertex == sink:
            return limit
        row = self._adjacency[vertex]
        while cursor[vertex] < len(row):
            edge = row[cursor[vertex]]
            neighbor = self._to[edge]
            if self._remaining[edge] > 0 and level[neighbor] == level[vertex] + 1:
                amount = self._augment_recursive(
                    neighbor, sink, min(limit, self._remaining[edge]), level, cursor)
                if amount:
                    self._remaining[edge] -= amount
                    self._remaining[edge ^ 1] += amount
                    return amount
            cursor[vertex] += 1
        level[vertex] = -1
        return 0
    # docs:end dinic-level-path-recursive

    def max_flow(self, source: int, sink: int, limit: int | None = None) -> int:
        """Mutate the residual network and return additional flow, capped by limit."""
        return self._run_flow(source, sink, limit, self._augment)

    def max_flow_recursive(self, source: int, sink: int, limit: int | None = None) -> int:
        """Send additional flow using recursive search on the level graph."""
        return self._run_flow(source, sink, limit, self._augment_recursive)

    def _run_flow(self, source: int, sink: int, limit: int | None,
                  search: Callable[[int, int, int, list[int], list[int]], int]) -> int:
        self._check_vertex(source)
        self._check_vertex(sink)
        if source == sink or (limit is not None and limit < 0):
            raise ValueError("invalid flow request")
        if limit is None:
            limit = sum(self._remaining[edge] for edge in self._adjacency[source])
        flow = 0
        while flow < limit:
            level = self._levels(source)
            if level[sink] == -1:
                break
            cursor = [0] * len(level)
            while flow < limit:
                amount = search(source, sink, limit - flow, level, cursor)
                if amount == 0:
                    break
                flow += amount
        return flow

    def min_cut_reachable(self, source: int) -> list[bool]:
        """Return the source side of a minimum cut after a completed maximum flow."""
        self._check_vertex(source)
        return [distance != -1 for distance in self._levels(source)]

    def flow_on_edge(self, edge: int) -> int:
        """Return flow on the original edge at this insertion position."""
        if not 0 <= edge < len(self._remaining) // 2:
            raise IndexError("invalid edge ID")
        return self._remaining[2 * edge + 1]


def flow_with_demands(n: int, edges: Sequence[tuple[int, int, int, int]],
                      terminals: tuple[int, int] | None = None) -> list[int] | None:
    """Return a feasible bounded flow for (from, to, lower, upper) edges."""
    if n < 0:
        raise ValueError("negative vertex count")
    if terminals is not None:
        source, sink = terminals
        if not (0 <= source < n and 0 <= sink < n) or source == sink:
            raise ValueError("invalid terminals")
    network = Dinic(n + 2)
    balance = [0] * n
    lowers = 0
    for a, b, lower, upper in edges:
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("invalid endpoint")
        if not 0 <= lower <= upper:
            raise ValueError("invalid bounds")
        lowers += lower
        balance[a] -= lower
        balance[b] += lower
        network.add_edge(a, b, upper - lower)
    if terminals is not None:
        network.add_edge(sink, source, lowers)
    required = 0
    for vertex, amount in enumerate(balance):
        if amount > 0:
            required += amount
            network.add_edge(n, vertex, amount)
        elif amount < 0:
            network.add_edge(vertex, n + 1, -amount)
    if network.max_flow(n, n + 1, required) != required:
        return None
    return [lower + network.flow_on_edge(edge) for edge, (_, _, lower, _) in enumerate(edges)]
