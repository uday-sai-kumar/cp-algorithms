"""Successive shortest paths and Hungarian assignment."""

from collections.abc import Sequence
from dataclasses import dataclass
from typing import NamedTuple


@dataclass
class _Arc:
    source: int
    target: int
    remaining: int
    cost: int


class MinCostFlowResult(NamedTuple):
    flow: int
    cost: int


def minimum_cost_flow(n: int, edges: Sequence[tuple[int, int, int, int]],
                      source: int, sink: int, limit: int) -> MinCostFlowResult:
    """Send up to limit units at minimum cost. Initial negative cycles are excluded."""
    if not (0 <= source < n and 0 <= sink < n) or source == sink or limit < 0:
        raise ValueError("invalid flow request")
    arcs = []
    for a, b, capacity, cost in edges:
        if not (0 <= a < n and 0 <= b < n):
            raise IndexError("edge endpoint is outside the network")
        if capacity < 0:
            raise ValueError("negative capacity")
        if capacity:
            arcs.extend((_Arc(a, b, capacity, cost), _Arc(b, a, 0, -cost)))

    flow = total_cost = 0
    while flow < limit:
        distance: list[int | None] = [None] * n
        distance[source] = 0
        predecessor = [-1] * n
        for step in range(n):
            changed = False
            for edge, arc in enumerate(arcs):
                start = distance[arc.source]
                if not arc.remaining or start is None:
                    continue
                candidate = start + arc.cost
                old = distance[arc.target]
                if old is None or candidate < old:
                    distance[arc.target] = candidate
                    predecessor[arc.target] = edge
                    changed = True
            if not changed:
                break
            if step == n - 1:
                raise ValueError("reachable negative-cost residual cycle")
        cost = distance[sink]
        if cost is None:
            break

        amount = limit - flow
        vertex = sink
        path = []
        while vertex != source:
            edge = predecessor[vertex]
            path.append(edge)
            arc = arcs[edge]
            amount = min(amount, arc.remaining)
            vertex = arc.source
        for edge in path:
            arcs[edge].remaining -= amount
            arcs[edge ^ 1].remaining += amount
        flow += amount
        total_cost += amount * cost
    return MinCostFlowResult(flow, total_cost)


class AssignmentResult(NamedTuple):
    cost: int
    column_for_row: list[int]


def hungarian_assignment(cost: Sequence[Sequence[int]]) -> AssignmentResult:
    """Assign each row to a distinct column at minimum total cost."""
    if not cost:
        return AssignmentResult(0, [])
    rows, columns = len(cost), len(cost[0])
    if rows > columns or any(len(entries) != columns for entries in cost):
        raise ValueError("expected a rectangle with at least as many columns as rows")

    row_price = [0] * (rows + 1)
    column_price = [0] * (columns + 1)
    matched = [0] * (columns + 1)
    parent_column = [0] * (columns + 1)
    for row in range(1, rows + 1):
        matched[0] = row
        current = 0
        slack: list[int | None] = [None] * (columns + 1)
        used = [False] * (columns + 1)
        while matched[current]:
            used[current] = True
            active_row = matched[current]
            delta = None
            next_column = 0
            for column in range(1, columns + 1):
                if used[column]:
                    continue
                reduced = cost[active_row - 1][column - 1] - row_price[active_row] - column_price[column]
                if slack[column] is None or reduced < slack[column]:
                    slack[column] = reduced
                    parent_column[column] = current
                if delta is None or slack[column] < delta:
                    delta, next_column = slack[column], column
            for column in range(columns + 1):
                if used[column]:
                    row_price[matched[column]] += delta
                    if column:
                        column_price[column] -= delta
                elif slack[column] is not None:
                    slack[column] -= delta
            current = next_column
        while current:
            previous = parent_column[current]
            matched[current] = matched[previous]
            current = previous

    column_for_row = [0] * rows
    for column, row in enumerate(matched[1:]):
        if row:
            column_for_row[row - 1] = column
    total = sum(cost[row][column] for row, column in enumerate(column_for_row))
    return AssignmentResult(total, column_for_row)
