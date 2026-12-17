"""Seeded minimization by simulated annealing with exponential cooling."""

from collections.abc import Callable
from math import exp, isfinite, log
from random import Random
from typing import TypeVar

State = TypeVar("State")


def simulated_annealing(
    current: State, energy: Callable[[State], float],
    proposal: Callable[[State, Random], State], steps: int,
    start_temperature: float, stop_temperature: float, seed: int,
) -> tuple[State, float]:
    """Return the best state seen. proposal must leave the old state intact."""
    if (steps < 0 or not isfinite(start_temperature) or not isfinite(stop_temperature)
            or not 0 < stop_temperature <= start_temperature):
        raise ValueError("need nonnegative steps and positive temperatures in cooling order")
    score = float(energy(current))
    if not isfinite(score):
        raise ValueError("initial energy must be finite")
    best, best_score = current, score
    generator = Random(seed)
    start, stop = log(start_temperature), log(stop_temperature)
    for step in range(steps):
        fraction = step / (steps - 1) if steps > 1 else 0
        temperature = exp(start * (1 - fraction) + stop * fraction)
        candidate = proposal(current, generator)
        candidate_score = float(energy(candidate))
        if not isfinite(candidate_score):
            continue
        if candidate_score <= score or generator.random() < exp((score - candidate_score) / temperature):
            current, score = candidate, candidate_score
            if score < best_score:
                best, best_score = current, score
    return best, best_score
