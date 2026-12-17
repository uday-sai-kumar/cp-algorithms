"""Disjoint set union using path halving and union by size."""


class DisjointSet:
    def __init__(self, size: int) -> None:
        if size < 0:
            raise ValueError("negative size")
        self._parent = list(range(size))
        self._size = [1] * size
        self._components = size

    # docs:begin find-root-iterative
    def find(self, vertex: int) -> int:
        if not 0 <= vertex < len(self._parent):
            raise IndexError("invalid vertex")
        while self._parent[vertex] != vertex:
            self._parent[vertex] = self._parent[self._parent[vertex]]
            vertex = self._parent[vertex]
        return vertex
    # docs:end find-root-iterative

    # docs:begin find-root-recursive
    def find_recursive(self, vertex: int) -> int:
        if not 0 <= vertex < len(self._parent):
            raise IndexError("invalid vertex")
        if self._parent[vertex] != vertex:
            self._parent[vertex] = self.find_recursive(self._parent[vertex])
        return self._parent[vertex]
    # docs:end find-root-recursive

    def unite(self, a: int, b: int) -> bool:
        a, b = self.find(a), self.find(b)
        if a == b:
            return False
        if self._size[a] < self._size[b]:
            a, b = b, a
        self._parent[b] = a
        self._size[a] += self._size[b]
        self._components -= 1
        return True

    def component_size(self, vertex: int) -> int:
        return self._size[self.find(vertex)]

    def components(self) -> int:
        return self._components
