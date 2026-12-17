"""Count painted edges on tree paths with signed Euler traversal events."""

from collections.abc import Sequence

from structures_algorithms.fenwick import Fenwick

from .tree import EulerTourLca


class TreePainting:
    def __init__(self, n: int, edges: Sequence[tuple[int, int]], root: int = 0,
                 *, recursive: bool = False) -> None:
        self._lca = EulerTourLca(n, edges, root, recursive=recursive)
        self._position = [0] * n
        self._forward = [0] * len(edges)
        self._backward = [0] * len(edges)
        self._painted = [False] * len(edges)
        self._counts = Fenwick([0] * (2 * len(edges)))
        graph: list[list[tuple[int, int]]] = [[] for _ in range(n)]
        for index, (u, v) in enumerate(edges):
            graph[u].append((v, index))
            graph[v].append((u, index))
        schedule = self._schedule_recursive if recursive else self._schedule_iterative
        schedule(graph, root)

    # docs:begin tree-painting-events-iterative
    def _schedule_iterative(self, graph: list[list[tuple[int, int]]], root: int) -> None:
        stack = [(root, root, 0, iter(graph[root]))]
        time = 0
        while stack:
            vertex, parent, incoming, row = stack[-1]
            item = next(row, None)
            if item is None:
                if len(stack) > 1:
                    self._backward[incoming] = time
                    time += 1
                stack.pop()
                continue
            child, edge = item
            if child == parent:
                continue
            self._forward[edge] = time
            time += 1
            self._position[child] = time
            stack.append((child, vertex, edge, iter(graph[child])))
    # docs:end tree-painting-events-iterative

    # docs:begin tree-painting-events-recursive
    def _schedule_recursive(self, graph: list[list[tuple[int, int]]], root: int) -> None:
        time = 0

        def visit(vertex: int, parent: int) -> None:
            nonlocal time
            for child, edge in graph[vertex]:
                if child == parent:
                    continue
                self._forward[edge] = time
                time += 1
                self._position[child] = time
                visit(child, vertex)
                self._backward[edge] = time
                time += 1

        visit(root, root)
    # docs:end tree-painting-events-recursive

    def set_painted(self, edge: int, painted: bool) -> None:
        if not 0 <= edge < len(self._painted):
            raise IndexError("invalid edge index")
        if self._painted[edge] == painted:
            return
        self._painted[edge] = painted
        change = 1 if painted else -1
        self._counts.add(self._forward[edge], change)
        self._counts.add(self._backward[edge], -change)

    def path_count(self, u: int, v: int) -> int:
        ancestor = self._lca.lca(u, v)
        prefix = self._counts.prefix_sum
        return prefix(self._position[u]) + prefix(self._position[v]) - 2 * prefix(self._position[ancestor])
