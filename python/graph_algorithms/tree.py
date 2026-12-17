"""Binary lifting over a nonempty undirected tree."""

from collections.abc import Sequence


class LowestCommonAncestor:
    def __init__(self, n: int, edges: Sequence[tuple[int, int]], root: int = 0) -> None:
        if not 0 <= root < n or len(edges) != n - 1:
            raise ValueError("expected a nonempty rooted tree")
        graph = [[] for _ in range(n)]
        for a, b in edges:
            if not (0 <= a < n and 0 <= b < n):
                raise IndexError("edge endpoint is outside the tree")
            graph[a].append(b)
            graph[b].append(a)

        self._depth = [-1] * n
        self._depth[root] = 0
        parent = [root] * n
        queue = [root]
        for vertex in queue:
            for neighbor in graph[vertex]:
                if self._depth[neighbor] == -1:
                    parent[neighbor] = vertex
                    self._depth[neighbor] = self._depth[vertex] + 1
                    queue.append(neighbor)
        if len(queue) != n:
            raise ValueError("tree must be connected")
        self._ancestors = [parent]
        for _ in range(1, n.bit_length()):
            previous = self._ancestors[-1]
            self._ancestors.append([previous[vertex] for vertex in previous])

    def _check_vertex(self, vertex: int) -> None:
        if not 0 <= vertex < len(self._depth):
            raise IndexError("vertex is outside the tree")

    def _lift(self, vertex: int, steps: int) -> int:
        bit = 0
        while steps:
            if steps & 1:
                vertex = self._ancestors[bit][vertex]
            bit += 1
            steps >>= 1
        return vertex

    def kth_ancestor(self, vertex: int, steps: int) -> int | None:
        self._check_vertex(vertex)
        if steps < 0:
            raise ValueError("negative ancestor distance")
        return self._lift(vertex, steps) if steps <= self._depth[vertex] else None

    def lca(self, a: int, b: int) -> int:
        self._check_vertex(a)
        self._check_vertex(b)
        if self._depth[a] < self._depth[b]:
            a, b = b, a
        a = self._lift(a, self._depth[a] - self._depth[b])
        if a == b:
            return a
        for level in reversed(self._ancestors):
            if level[a] != level[b]:
                a, b = level[a], level[b]
        return self._ancestors[0][a]

    def distance(self, a: int, b: int) -> int:
        ancestor = self.lca(a, b)
        return self._depth[a] + self._depth[b] - 2 * self._depth[ancestor]


class EulerTourLca:
    """Answer rooted LCA queries with a sparse table of Euler-tour depths."""

    def __init__(self, n: int, edges: Sequence[tuple[int, int]], root: int = 0) -> None:
        if not 0 <= root < n or len(edges) != n - 1:
            raise ValueError("expected a nonempty rooted tree")
        graph = [[] for _ in range(n)]
        for a, b in edges:
            if not (0 <= a < n and 0 <= b < n):
                raise IndexError("edge endpoint is outside the tree")
            graph[a].append(b)
            graph[b].append(a)
        first, depth = [0] * n, [-1] * n
        depth[root] = 0
        reached = 1
        tour = [root]
        stack = [(root, iter(graph[root]))]
        while stack:
            vertex, row = stack[-1]
            neighbor = next(row, None)
            if neighbor is None:
                stack.pop()
                if stack:
                    tour.append(stack[-1][0])
            elif depth[neighbor] == -1:
                reached += 1
                depth[neighbor] = depth[vertex] + 1
                first[neighbor] = len(tour)
                tour.append(neighbor)
                stack.append((neighbor, iter(graph[neighbor])))
        if reached != n:
            raise ValueError("tree must be connected")

        self._first = first
        self._depth = depth
        self._minimum = [tour]
        for level in range(1, len(tour).bit_length()):
            previous = self._minimum[-1]
            half = 1 << (level - 1)
            self._minimum.append([
                self._shallower(previous[i], previous[i + half])
                for i in range(len(previous) - half)
            ])

    def _shallower(self, a: int, b: int) -> int:
        return a if self._depth[a] <= self._depth[b] else b

    def lca(self, a: int, b: int) -> int:
        if not (0 <= a < len(self._first) and 0 <= b < len(self._first)):
            raise IndexError("vertex is outside the tree")
        left, right = sorted((self._first[a], self._first[b]))
        level = (right - left + 1).bit_length() - 1
        row = self._minimum[level]
        return self._shallower(row[left], row[right + 1 - (1 << level)])
