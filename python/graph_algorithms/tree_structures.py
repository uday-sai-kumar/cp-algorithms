"""Tarjan offline LCA, centroid decomposition, and heavy-light decomposition."""

from collections.abc import Callable, Sequence
from typing import NamedTuple


def _root_tree(n: int, edges: Sequence[tuple[int, int]], root: int):
    if not 0 <= root < n or len(edges) != n - 1:
        raise ValueError("expected a nonempty rooted tree")
    graph = [[] for _ in range(n)]
    for a, b in edges:
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("invalid edge endpoint")
        graph[a].append(b)
        graph[b].append(a)
    parent = [-1] * n
    parent[root] = root
    depth = [0] * n
    order = [root]
    for vertex in order:
        for neighbor in graph[vertex]:
            if parent[neighbor] == -1:
                parent[neighbor] = vertex
                depth[neighbor] = depth[vertex] + 1
                order.append(neighbor)
    if len(order) != n:
        raise ValueError("tree must be connected")
    return graph, parent, depth, order


# docs:begin tarjan-lca-walk-iterative
def _tarjan_walk_iterative(graph: list[list[int]], parent: list[int], root: int,
                          finish: Callable[[int], None],
                          join: Callable[[int, int], None]) -> None:
    frames = [(root, iter(graph[root]))]
    while frames:
        vertex, row = frames[-1]
        neighbor = next(row, None)
        if neighbor is not None:
            if neighbor != parent[vertex]:
                frames.append((neighbor, iter(graph[neighbor])))
            continue
        finish(vertex)
        if vertex != root:
            join(parent[vertex], vertex)
        frames.pop()
# docs:end tarjan-lca-walk-iterative


# docs:begin tarjan-lca-walk-recursive
def _tarjan_walk_recursive(graph: list[list[int]], parent: list[int], root: int,
                          finish: Callable[[int], None],
                          join: Callable[[int, int], None]) -> None:
    def visit(vertex: int) -> None:
        for neighbor in graph[vertex]:
            if neighbor != parent[vertex]:
                visit(neighbor)
                join(vertex, neighbor)
        finish(vertex)

    visit(root)
# docs:end tarjan-lca-walk-recursive


def tarjan_offline_lca(n: int, edges: Sequence[tuple[int, int]],
                       queries: Sequence[tuple[int, int]], root: int = 0,
                       *, recursive: bool = False) -> list[int]:
    """Answer a batch of rooted lowest common ancestor queries."""
    graph, parent, _, _ = _root_tree(n, edges, root)
    pending = [[] for _ in range(n)]
    for index, (a, b) in enumerate(queries):
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("invalid query vertex")
        pending[a].append((b, index))
        pending[b].append((a, index))

    leader = list(range(n))
    size = [1] * n
    ancestor = list(range(n))
    finished = [False] * n
    answer = [0] * len(queries)

    def find(vertex: int) -> int:
        while vertex != leader[vertex]:
            leader[vertex] = leader[leader[vertex]]
            vertex = leader[vertex]
        return vertex

    def finish(vertex: int) -> None:
        finished[vertex] = True
        for other, query in pending[vertex]:
            if finished[other]:
                answer[query] = ancestor[find(other)]

    def join(up: int, child: int) -> None:
        a, b = find(up), find(child)
        if size[a] < size[b]:
            a, b = b, a
        leader[b] = a
        size[a] += size[b]
        ancestor[a] = up

    walk = _tarjan_walk_recursive if recursive else _tarjan_walk_iterative
    walk(graph, parent, root, finish, join)
    return answer


# docs:begin centroid-decomposition-iterative
def _centroid_walk_iterative(graph: list[list[int]], removed: list[bool],
                             split: Callable[[int, int], int]) -> None:
    pending = [(0, -1)]
    while pending:
        seed, previous = pending.pop()
        center = split(seed, previous)
        pending.extend((neighbor, center) for neighbor in graph[center] if not removed[neighbor])
# docs:end centroid-decomposition-iterative


# docs:begin centroid-decomposition-recursive
def _centroid_walk_recursive(graph: list[list[int]], removed: list[bool],
                             split: Callable[[int, int], int]) -> None:
    def divide(seed: int, previous: int) -> None:
        center = split(seed, previous)
        for neighbor in graph[center]:
            if not removed[neighbor]:
                divide(neighbor, center)

    divide(0, -1)
# docs:end centroid-decomposition-recursive


def centroid_decomposition(n: int, edges: Sequence[tuple[int, int]],
                           *, recursive: bool = False) -> list[int]:
    """Return the centroid-tree parent of every vertex, using -1 for the root."""
    if n == 0 and not edges:
        return []
    graph, _, _, _ = _root_tree(n, edges, 0)
    parent = [-1] * n
    local_parent = [-1] * n
    size = [1] * n
    removed = [False] * n
    def split(seed: int, previous: int) -> int:
        component = [seed]
        local_parent[seed] = -1
        for vertex in component:
            for neighbor in graph[vertex]:
                if not removed[neighbor] and neighbor != local_parent[vertex]:
                    local_parent[neighbor] = vertex
                    component.append(neighbor)
        for vertex in component:
            size[vertex] = 1
        for vertex in reversed(component):
            up = local_parent[vertex]
            if up != -1:
                size[up] += size[vertex]
        total = len(component)
        for vertex in component:
            largest = total - size[vertex]
            for neighbor in graph[vertex]:
                if not removed[neighbor] and local_parent[neighbor] == vertex:
                    largest = max(largest, size[neighbor])
            if largest <= total // 2:
                center = vertex
                break
        removed[center] = True
        parent[center] = previous
        return center

    walk = _centroid_walk_recursive if recursive else _centroid_walk_iterative
    walk(graph, removed, split)
    return parent


class TreePathSegment(NamedTuple):
    left: int
    right: int
    reversed: bool


class HeavyLightDecomposition:
    """Map rooted subtrees and ordered vertex paths to half-open base-array ranges."""

    def __init__(self, n: int, edges: Sequence[tuple[int, int]], root: int = 0,
                 *, recursive: bool = False) -> None:
        graph, self._parent, self._depth, order = _root_tree(n, edges, root)
        self._size = [1] * n
        heavy = [-1] * n
        for vertex in reversed(order):
            if vertex != root:
                up = self._parent[vertex]
                self._size[up] += self._size[vertex]
                if heavy[up] == -1 or self._size[vertex] > self._size[heavy[up]]:
                    heavy[up] = vertex

        self._head = [0] * n
        self._position = [0] * n
        self._vertices = []
        layout = self._layout_recursive if recursive else self._layout_iterative
        layout(graph, heavy, root)

    # docs:begin heavy-light-layout-iterative
    def _layout_iterative(self, graph: list[list[int]], heavy: list[int], root: int) -> None:
        pending = [root]
        while pending:
            head = pending.pop()
            vertex = head
            while vertex != -1:
                self._head[vertex] = head
                self._position[vertex] = len(self._vertices)
                self._vertices.append(vertex)
                pending.extend(neighbor for neighbor in graph[vertex]
                               if neighbor not in (self._parent[vertex], heavy[vertex]))
                vertex = heavy[vertex]
    # docs:end heavy-light-layout-iterative

    # docs:begin heavy-light-layout-recursive
    def _layout_recursive(self, graph: list[list[int]], heavy: list[int], root: int) -> None:
        def visit(vertex: int, head: int) -> None:
            self._head[vertex] = head
            self._position[vertex] = len(self._vertices)
            self._vertices.append(vertex)
            if heavy[vertex] != -1:
                visit(heavy[vertex], head)
            for neighbor in reversed(graph[vertex]):
                if neighbor not in (self._parent[vertex], heavy[vertex]):
                    visit(neighbor, neighbor)

        visit(root, root)
    # docs:end heavy-light-layout-recursive

    def position(self, vertex: int) -> int:
        if not 0 <= vertex < len(self._position):
            raise IndexError("invalid vertex")
        return self._position[vertex]

    def vertex_at(self, index: int) -> int:
        if not 0 <= index < len(self._vertices):
            raise IndexError("invalid position")
        return self._vertices[index]

    def subtree_range(self, vertex: int) -> tuple[int, int]:
        begin = self.position(vertex)
        return begin, begin + self._size[vertex]

    def path_segments(self, a: int, b: int) -> list[TreePathSegment]:
        self.position(a)
        self.position(b)
        left, right = [], []
        head, depth, position = self._head, self._depth, self._position
        while head[a] != head[b]:
            if depth[head[a]] >= depth[head[b]]:
                left.append(TreePathSegment(position[head[a]], position[a] + 1, True))
                a = self._parent[head[a]]
            else:
                right.append(TreePathSegment(position[head[b]], position[b] + 1, False))
                b = self._parent[head[b]]
        if depth[a] >= depth[b]:
            left.append(TreePathSegment(position[b], position[a] + 1, True))
        else:
            left.append(TreePathSegment(position[a], position[b] + 1, False))
        left.extend(reversed(right))
        return left
