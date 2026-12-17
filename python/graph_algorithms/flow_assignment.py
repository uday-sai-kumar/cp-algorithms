"""Reduce complete assignment to unit-capacity minimum-cost flow."""

from collections.abc import Sequence

from .optimization import AssignmentResult, minimum_cost_flow


def _columns(cost: Sequence[Sequence[int]]) -> int:
    if not cost:
        return 0
    columns = len(cost[0])
    if len(cost) > columns or any(len(row) != columns for row in cost):
        raise ValueError("expected a rectangle with at least as many columns as rows")
    return columns


def _suffix_cost(cost: Sequence[Sequence[int]], first: int, available: list[bool]) -> int:
    rows, columns = len(cost) - first, len(available)
    if not rows:
        return 0
    source, sink = rows + columns, rows + columns + 1
    edges = [(source, row, 1, 0) for row in range(rows)]
    edges += [(row, rows + col, 1, cost[first + row][col])
              for row in range(rows) for col, usable in enumerate(available) if usable]
    edges += [(rows + col, sink, 1, 0) for col, usable in enumerate(available) if usable]
    answer = minimum_cost_flow(sink + 1, edges, source, sink, rows)
    if answer.flow != rows:
        raise RuntimeError("complete assignment should be feasible")
    return answer.cost


def flow_assignment_cost(cost: Sequence[Sequence[int]]) -> int:
    return _suffix_cost(cost, 0, [True] * _columns(cost))


def flow_assignment(cost: Sequence[Sequence[int]]) -> AssignmentResult:
    """Recover the lexicographically first optimum by re-solving suffixes."""
    available = [True] * _columns(cost)
    optimum = remaining = _suffix_cost(cost, 0, available)
    columns = []
    for row, costs in enumerate(cost):
        for col, value in enumerate(costs):
            if not available[col]:
                continue
            available[col] = False
            tail = _suffix_cost(cost, row + 1, available)
            if value + tail == remaining:
                columns.append(col)
                remaining = tail
                break
            available[col] = True
        else:
            raise RuntimeError("no optimal suffix candidate")
    return AssignmentResult(optimum, columns)
