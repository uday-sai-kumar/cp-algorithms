"""Run-length paths for positive rationals and ordered Farey fractions."""

from collections.abc import Sequence


def stern_brocot_path(numerator: int, denominator: int) -> list[tuple[str, int]]:
    if min(numerator, denominator) <= 0:
        raise ValueError("expected positive rational")
    path = []
    while numerator != denominator:
        if numerator < denominator:
            steps = (denominator - 1) // numerator
            path.append(("L", steps))
            denominator -= steps * numerator
        else:
            steps = (numerator - 1) // denominator
            path.append(("R", steps))
            numerator -= steps * denominator
    return path


def stern_brocot_decode(path: Sequence[tuple[str, int]]) -> tuple[int, int]:
    numerator = denominator = 1
    for direction, steps in reversed(path):
        if steps <= 0 or direction not in ("L", "R"):
            raise ValueError("invalid run")
        if direction == "R":
            numerator += steps * denominator
        else:
            denominator += steps * numerator
    return numerator, denominator


def farey_sequence(order: int) -> list[tuple[int, int]]:
    if order <= 0:
        raise ValueError("expected positive order")
    sequence = [(0, 1)]
    a, b, c, d = 0, 1, 1, order
    while True:
        sequence.append((c, d))
        if c == d:
            return sequence
        steps = (order + b) // d
        a, b, c, d = c, d, steps * c - a, steps * d - b
