"""Linear-preprocessing range minima and Euler-tour LCA."""

from collections.abc import Sequence


class PlusMinusOneRmq:
    """Block-shape micro tables and a sparse table over block minima."""

    def __init__(self, values: Sequence[int]) -> None:
        if not values:
            raise ValueError("RMQ requires values")
        self._values = list(values)
        if any(abs(self._values[i] - self._values[i - 1]) != 1 for i in range(1, len(values))):
            raise ValueError("adjacent values must differ by exactly one")
        self._width = max(1, (len(values).bit_length() - 1) // 2)
        self._masks = []
        self._micro = {}
        block_minima = []
        for block, begin in enumerate(range(0, len(values), self._width)):
            count = min(self._width, len(values) - begin)
            mask = 0
            for offset in range(1, count):
                if values[begin + offset] > values[begin + offset - 1]:
                    mask |= 1 << (offset - 1)
            self._masks.append(mask)
            if mask not in self._micro:
                self._micro[mask] = self._make_table(mask)
            block_minima.append(self._inside(block, 0, count - 1))
        self._macro = [block_minima]
        for level in range(1, len(block_minima).bit_length()):
            previous = self._macro[-1]
            half = 1 << (level - 1)
            self._macro.append([self._better(previous[i], previous[i + half])
                                for i in range(len(previous) - half)])

    def _better(self, a: int, b: int) -> int:
        if self._values[a] != self._values[b]:
            return a if self._values[a] < self._values[b] else b
        return min(a, b)

    def _make_table(self, mask: int) -> list[int]:
        height = [0]
        for i in range(self._width - 1):
            height.append(height[-1] + (1 if (mask >> i) & 1 else -1))
        table = [0] * (self._width * self._width)
        for left in range(self._width):
            best = left
            for right in range(left, self._width):
                if height[right] < height[best]:
                    best = right
                table[left * self._width + right] = best
        return table

    def _inside(self, block: int, left: int, right: int) -> int:
        return block * self._width + self._micro[self._masks[block]][left * self._width + right]

    def minimum_index(self, left: int, right: int) -> int:
        """Return the leftmost minimum in a nonempty half-open interval."""
        if not 0 <= left < right <= len(self._values):
            raise IndexError("invalid RMQ interval")
        right -= 1
        first, begin = divmod(left, self._width)
        last, end = divmod(right, self._width)
        if first == last:
            return self._inside(first, begin, end)
        answer = self._better(self._inside(first, begin, self._width - 1),
                              self._inside(last, 0, end))
        if last > first + 1:
            level = (last - first - 1).bit_length() - 1
            row = self._macro[level]
            answer = self._better(answer, self._better(row[first + 1], row[last - (1 << level)]))
        return answer


class FarachColtonBenderLca:
    def __init__(self, n: int, edges: Sequence[tuple[int, int]], root: int = 0) -> None:
        if not 0 <= root < n or len(edges) != n - 1:
            raise ValueError("expected a nonempty rooted tree")
        graph = [[] for _ in range(n)]
        for a, b in edges:
            if not (0 <= a < n and 0 <= b < n):
                raise IndexError("invalid edge endpoint")
            graph[a].append(b)
            graph[b].append(a)

        self._first = [0] * n
        self._tour = [root]
        depth = [-1] * n
        depth[root] = 0
        reached = 1
        frames = [(root, iter(graph[root]))]
        while frames:
            vertex, row = frames[-1]
            neighbor = next(row, None)
            if neighbor is None:
                frames.pop()
                if frames:
                    self._tour.append(frames[-1][0])
            elif depth[neighbor] == -1:
                depth[neighbor] = depth[vertex] + 1
                reached += 1
                self._first[neighbor] = len(self._tour)
                self._tour.append(neighbor)
                frames.append((neighbor, iter(graph[neighbor])))
        if reached != n:
            raise ValueError("tree must be connected")
        self._rmq = PlusMinusOneRmq([depth[vertex] for vertex in self._tour])

    def lca(self, a: int, b: int) -> int:
        if not (0 <= a < len(self._first) and 0 <= b < len(self._first)):
            raise IndexError("invalid query vertex")
        left, right = sorted((self._first[a], self._first[b]))
        return self._tour[self._rmq.minimum_index(left, right + 1)]


class LinearRangeMinimum:
    """Reduce general RMQ to LCA in a Cartesian tree."""

    def __init__(self, values: Sequence[int]) -> None:
        if not values:
            raise ValueError("RMQ requires values")
        self._size = len(values)
        parent = [-1] * self._size
        spine = []
        for vertex, value in enumerate(values):
            displaced = -1
            while spine and value < values[spine[-1]]:
                displaced = spine.pop()
            if spine:
                parent[vertex] = spine[-1]
            if displaced != -1:
                parent[displaced] = vertex
            spine.append(vertex)
        edges = [(up, vertex) for vertex, up in enumerate(parent) if up != -1]
        self._lca = FarachColtonBenderLca(self._size, edges, spine[0])

    def minimum_index(self, left: int, right: int) -> int:
        if not 0 <= left < right <= self._size:
            raise IndexError("invalid RMQ interval")
        return self._lca.lca(left, right - 1)
