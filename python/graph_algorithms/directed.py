"""DAG ordering, strongly connected components, and 2-SAT."""

from collections import deque
from collections.abc import Sequence


# docs:begin topological-order-iterative
def topological_order(graph: Sequence[Sequence[int]]) -> list[int] | None:
    """Return a topological vertex order, or None if there is a cycle."""
    indegree = [0] * len(graph)
    for row in graph:
        for neighbor in row:
            indegree[neighbor] += 1
    ready = deque(i for i, degree in enumerate(indegree) if degree == 0)
    order = []
    while ready:
        vertex = ready.popleft()
        order.append(vertex)
        for neighbor in graph[vertex]:
            indegree[neighbor] -= 1
            if indegree[neighbor] == 0:
                ready.append(neighbor)
    return order if len(order) == len(graph) else None
# docs:end topological-order-iterative


# docs:begin topological-order-recursive
def topological_order_recursive(graph: Sequence[Sequence[int]]) -> list[int] | None:
    """Return reverse DFS finishing order, or None if an edge closes a cycle."""
    state = [0] * len(graph)
    order = []

    def visit(vertex: int) -> bool:
        state[vertex] = 1
        for neighbor in graph[vertex]:
            if state[neighbor] == 1:
                return False
            if state[neighbor] == 0 and not visit(neighbor):
                return False
        state[vertex] = 2
        order.append(vertex)
        return True

    for root in range(len(graph)):
        if state[root] == 0 and not visit(root):
            return None
    order.reverse()
    return order
# docs:end topological-order-recursive


def _transpose(graph: Sequence[Sequence[int]]) -> list[list[int]]:
    reversed_graph = [[] for _ in graph]
    for vertex, row in enumerate(graph):
        for neighbor in row:
            reversed_graph[neighbor].append(vertex)
    return reversed_graph


# docs:begin kosaraju-iterative
def strongly_connected_components(graph: Sequence[Sequence[int]]) -> list[list[int]]:
    """Return Kosaraju components in topological order of the condensation DAG."""
    n = len(graph)
    transpose = _transpose(graph)

    seen = [False] * n
    finish = []
    for root in range(n):
        if seen[root]:
            continue
        seen[root] = True
        stack = [(root, iter(graph[root]))]
        while stack:
            vertex, edges = stack[-1]
            neighbor = next(edges, None)
            if neighbor is None:
                finish.append(vertex)
                stack.pop()
            elif not seen[neighbor]:
                seen[neighbor] = True
                stack.append((neighbor, iter(graph[neighbor])))

    component = [-1] * n
    groups = []
    for root in reversed(finish):
        if component[root] != -1:
            continue
        number = len(groups)
        group = [root]
        component[root] = number
        for vertex in group:
            for neighbor in transpose[vertex]:
                if component[neighbor] == -1:
                    component[neighbor] = number
                    group.append(neighbor)
        groups.append(group)
    return groups
# docs:end kosaraju-iterative


# docs:begin kosaraju-recursive
def strongly_connected_components_recursive(graph: Sequence[Sequence[int]]) -> list[list[int]]:
    """Return Kosaraju components using recursive DFS in both passes."""
    transpose = _transpose(graph)
    seen = [False] * len(graph)
    finish = []

    def visit(vertex: int) -> None:
        seen[vertex] = True
        for neighbor in graph[vertex]:
            if not seen[neighbor]:
                visit(neighbor)
        finish.append(vertex)

    for root in range(len(graph)):
        if not seen[root]:
            visit(root)

    seen = [False] * len(graph)
    groups = []

    def collect(vertex: int, group: list[int]) -> None:
        seen[vertex] = True
        group.append(vertex)
        for neighbor in transpose[vertex]:
            if not seen[neighbor]:
                collect(neighbor, group)

    for root in reversed(finish):
        if not seen[root]:
            group: list[int] = []
            collect(root, group)
            groups.append(group)
    return groups
# docs:end kosaraju-recursive


def _restore_cycle(vertex: int, ancestor: int, parent: list[int]) -> list[int]:
    cycle = [vertex]
    while cycle[-1] != ancestor:
        cycle.append(parent[cycle[-1]])
    cycle.reverse()
    cycle.append(ancestor)
    return cycle


# docs:begin directed-cycle-iterative
def find_directed_cycle(graph: Sequence[Sequence[int]]) -> list[int] | None:
    """Return cycle vertices with the first repeated at the end, or None."""
    state = [0] * len(graph)
    parent = [-1] * len(graph)
    for root in range(len(graph)):
        if state[root]:
            continue
        state[root] = 1
        stack = [(root, iter(graph[root]))]
        while stack:
            vertex, edges = stack[-1]
            neighbor = next(edges, None)
            if neighbor is None:
                state[vertex] = 2
                stack.pop()
            elif state[neighbor] == 0:
                state[neighbor] = 1
                parent[neighbor] = vertex
                stack.append((neighbor, iter(graph[neighbor])))
            elif state[neighbor] == 1:
                return _restore_cycle(vertex, neighbor, parent)
    return None
# docs:end directed-cycle-iterative


# docs:begin directed-cycle-recursive
def find_directed_cycle_recursive(graph: Sequence[Sequence[int]]) -> list[int] | None:
    """Find a directed cycle by following active recursive DFS branches."""
    state = [0] * len(graph)
    parent = [-1] * len(graph)

    def visit(vertex: int) -> list[int] | None:
        state[vertex] = 1
        for neighbor in graph[vertex]:
            if state[neighbor] == 1:
                return _restore_cycle(vertex, neighbor, parent)
            if state[neighbor] == 0:
                parent[neighbor] = vertex
                cycle = visit(neighbor)
                if cycle is not None:
                    return cycle
        state[vertex] = 2
        return None

    for root in range(len(graph)):
        if state[root] == 0:
            cycle = visit(root)
            if cycle is not None:
                return cycle
    return None
# docs:end directed-cycle-recursive


class TwoSat:
    """A formula made of clauses containing two boolean literals."""

    def __init__(self, variables: int) -> None:
        if variables < 0:
            raise ValueError("variable count must be nonnegative")
        self._implication = [[] for _ in range(2 * variables)]

    def _literal(self, variable: int, value: bool) -> int:
        if not 0 <= variable < len(self._implication) // 2:
            raise IndexError("variable is outside the formula")
        return 2 * variable + bool(value)

    def add_clause(self, a: int, a_value: bool, b: int, b_value: bool) -> None:
        """Add (x_a == a_value) OR (x_b == b_value)."""
        lhs = self._literal(a, a_value)
        rhs = self._literal(b, b_value)
        self._implication[lhs ^ 1].append(rhs)
        self._implication[rhs ^ 1].append(lhs)

    def solve(self) -> list[bool] | None:
        """Return a satisfying assignment or None."""
        component = [0] * len(self._implication)
        for number, group in enumerate(strongly_connected_components(self._implication)):
            for vertex in group:
                component[vertex] = number
        assignment = []
        for negative, positive in zip(component[::2], component[1::2]):
            if negative == positive:
                return None
            assignment.append(positive > negative)
        return assignment
