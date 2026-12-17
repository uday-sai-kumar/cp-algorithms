"""Bridge counts under insertions into an undirected multigraph."""


class OnlineBridges:
    def __init__(self, vertices: int) -> None:
        if vertices < 0:
            raise ValueError("negative vertex count")
        self._block = list(range(vertices))
        self._component = list(range(vertices))
        self._component_size = [1] * vertices
        self._parent = [-1] * vertices
        self._visited = [0] * vertices
        self._stamp = 0
        self._bridges = 0

    def bridge_count(self) -> int:
        return self._bridges

    def _find_block(self, vertex: int) -> int:
        if vertex == -1:
            return -1
        root = vertex
        while self._block[root] != root:
            root = self._block[root]
        while vertex != root:
            self._block[vertex], vertex = root, self._block[vertex]
        return root

    def _find_component(self, vertex: int) -> int:
        vertex = self._find_block(vertex)
        root = vertex
        while True:
            neighbor = self._find_block(self._component[root])
            if neighbor == root:
                break
            root = neighbor
        while vertex != root:
            neighbor = self._find_block(self._component[vertex])
            self._component[vertex] = root
            vertex = neighbor
        return root

    def _reroot(self, vertex: int) -> None:
        root, child = vertex, -1
        while vertex != -1:
            neighbor = self._find_block(self._parent[vertex])
            self._parent[vertex] = child
            self._component[vertex] = root
            child, vertex = vertex, neighbor
        self._component_size[root] = self._component_size[child]

    def _close_cycle(self, a: int, b: int) -> None:
        self._stamp += 1
        paths = [[], []]
        endpoints = [a, b]
        side = 0
        while True:
            vertex = self._find_block(endpoints[side])
            if vertex != -1:
                paths[side].append(vertex)
                if self._visited[vertex] == self._stamp:
                    break
                self._visited[vertex] = self._stamp
                endpoints[side] = self._parent[vertex]
            side ^= 1
        common = vertex
        for path in paths:
            for vertex in path:
                if vertex == common:
                    break
                self._block[vertex] = common
                self._bridges -= 1

    def add_edge(self, a: int, b: int) -> int:
        """Insert an edge and return the new bridge count."""
        n = len(self._block)
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("invalid edge endpoint")
        a, b = self._find_block(a), self._find_block(b)
        if a == b:
            return self._bridges
        ac, bc = self._find_component(a), self._find_component(b)
        if ac == bc:
            self._close_cycle(a, b)
        else:
            if self._component_size[ac] > self._component_size[bc]:
                a, b = b, a
                ac, bc = bc, ac
            self._reroot(a)
            self._parent[a] = b
            self._component[a] = b
            self._component_size[bc] += self._component_size[a]
            self._bridges += 1
        return self._bridges
