"""Run-length paths for positive rationals and ordered Farey fractions."""

from collections.abc import Sequence


def _descend(numerator: int, denominator: int) -> tuple[tuple[str, int], int, int]:
    if numerator < denominator:
        steps = (denominator - 1) // numerator
        return ("L", steps), numerator, denominator - steps * numerator
    steps = (numerator - 1) // denominator
    return ("R", steps), numerator - steps * denominator, denominator


# docs:begin stern-path-iterative
def stern_brocot_path(numerator: int, denominator: int) -> list[tuple[str, int]]:
    if min(numerator, denominator) <= 0:
        raise ValueError("expected positive rational")
    path = []
    while numerator != denominator:
        run, numerator, denominator = _descend(numerator, denominator)
        path.append(run)
    return path
# docs:end stern-path-iterative


# docs:begin stern-path-recursive
def stern_brocot_path_recursive(numerator: int, denominator: int) -> list[tuple[str, int]]:
    if min(numerator, denominator) <= 0:
        raise ValueError("expected positive rational")
    path = []

    def encode(p: int, q: int) -> None:
        if p != q:
            run, p, q = _descend(p, q)
            path.append(run)
            encode(p, q)

    encode(numerator, denominator)
    return path
# docs:end stern-path-recursive


def _prepend(numerator: int, denominator: int, run: tuple[str, int]) -> tuple[int, int]:
    direction, steps = run
    if steps <= 0 or direction not in ("L", "R"):
        raise ValueError("invalid run")
    if direction == "R":
        return numerator + steps * denominator, denominator
    return numerator, denominator + steps * numerator


# docs:begin stern-decode-iterative
def stern_brocot_decode(path: Sequence[tuple[str, int]]) -> tuple[int, int]:
    numerator = denominator = 1
    for run in reversed(path):
        numerator, denominator = _prepend(numerator, denominator, run)
    return numerator, denominator
# docs:end stern-decode-iterative


# docs:begin stern-decode-recursive
def stern_brocot_decode_recursive(path: Sequence[tuple[str, int]]) -> tuple[int, int]:
    def decode(index: int) -> tuple[int, int]:
        if index == len(path):
            return 1, 1
        numerator, denominator = decode(index + 1)
        return _prepend(numerator, denominator, path[index])

    return decode(0)
# docs:end stern-decode-recursive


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
