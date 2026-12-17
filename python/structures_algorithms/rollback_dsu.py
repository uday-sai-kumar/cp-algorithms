"""Union by size with undo records and snapshot-based rollback."""


class RollbackDisjointSet:
    def __init__(self, size: int) -> None:
        if size < 0:
            raise ValueError("negative size")
        self._parent = list(range(size))
        self._sizes = [1] * size
        self._changes: list[tuple[int, int, int]] = []
        self._components = size

    def find(self, vertex: int) -> int:
        if not 0 <= vertex < len(self._parent):
            raise IndexError("invalid vertex")
        while self._parent[vertex] != vertex:
            vertex = self._parent[vertex]
        return vertex

    def unite(self, a: int, b: int) -> bool:
        a, b = self.find(a), self.find(b)
        if a == b:
            return False
        if self._sizes[a] < self._sizes[b]:
            a, b = b, a
        self._changes.append((b, a, self._sizes[a]))
        self._parent[b] = a
        self._sizes[a] += self._sizes[b]
        self._components -= 1
        return True

    def snapshot(self) -> int:
        return len(self._changes)

    def rollback(self, snapshot: int) -> None:
        if not 0 <= snapshot <= len(self._changes):
            raise IndexError("invalid snapshot")
        while len(self._changes) > snapshot:
            child, parent, old_size = self._changes.pop()
            self._parent[child] = child
            self._sizes[parent] = old_size
            self._components += 1

    def component_size(self, vertex: int) -> int:
        return self._sizes[self.find(vertex)]

    def components(self) -> int:
        return self._components
