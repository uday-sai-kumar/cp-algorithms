"""Normal-play impartial games on finite directed graphs."""

from collections import deque
from collections.abc import Sequence
from enum import Enum


def _predecessors(moves: Sequence[Sequence[int]]) -> tuple[list[list[int]], list[int]]:
    incoming: list[list[int]] = [[] for _ in moves]
    remaining = []
    for vertex, options in enumerate(moves):
        remaining.append(len(options))
        for target in options:
            if not 0 <= target < len(moves):
                raise IndexError("invalid destination")
            incoming[target].append(vertex)
    return incoming, remaining


def grundy_numbers(moves: Sequence[Sequence[int]]) -> list[int]:
    """Return Grundy numbers for a directed acyclic game graph."""
    incoming, remaining = _predecessors(moves)
    ready = deque(i for i, count in enumerate(remaining) if count == 0)
    values = [0] * len(moves)
    computed = 0
    while ready:
        vertex = ready.popleft()
        computed += 1
        child_values = {values[target] for target in moves[vertex]}
        value = 0
        while value in child_values:
            value += 1
        values[vertex] = value
        for source in incoming[vertex]:
            remaining[source] -= 1
            if remaining[source] == 0:
                ready.append(source)
    if computed != len(moves):
        raise ValueError("Grundy values require a DAG")
    return values


class GameOutcome(Enum):
    DRAW = "draw"
    WIN = "win"
    LOSE = "lose"


def game_outcomes(moves: Sequence[Sequence[int]]) -> list[GameOutcome]:
    """Classify all starting positions when endless play counts as a draw."""
    incoming, remaining = _predecessors(moves)
    results = [GameOutcome.DRAW] * len(moves)
    resolved = deque()
    for vertex, count in enumerate(remaining):
        if count == 0:
            results[vertex] = GameOutcome.LOSE
            resolved.append(vertex)

    while resolved:
        vertex = resolved.popleft()
        for parent in incoming[vertex]:
            if results[parent] != GameOutcome.DRAW:
                continue
            if results[vertex] == GameOutcome.LOSE:
                results[parent] = GameOutcome.WIN
            else:
                remaining[parent] -= 1
                if remaining[parent] != 0:
                    continue
                results[parent] = GameOutcome.LOSE
            resolved.append(parent)
    return results
