"""Floyd cycle detection and the Josephus survivor recurrence."""

from collections.abc import Callable
from typing import TypeVar

State = TypeVar("State")


def floyd_cycle(start: State, step: Callable[[State], State]) -> tuple[int, int]:
    """Return the noncyclic prefix length and cycle length."""
    slow, fast = step(start), step(step(start))
    while slow != fast:
        slow, fast = step(slow), step(step(fast))
    prefix = 0
    slow = start
    while slow != fast:
        slow, fast = step(slow), step(fast)
        prefix += 1
    length, fast = 1, step(slow)
    while fast != slow:
        fast = step(fast)
        length += 1
    return prefix, length


def josephus_survivor(count: int, step: int) -> int:
    """Return the zero-based survivor by eliminating every step-th person."""
    if count <= 0 or step <= 0:
        raise ValueError("count and step must be positive")
    survivor = 0
    for size in range(2, count + 1):
        survivor = (survivor + step) % size
    return survivor
