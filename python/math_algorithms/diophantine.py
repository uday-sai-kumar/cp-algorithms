"""One solution and the full solution family for a linear Diophantine equation."""

from typing import NamedTuple

from .euclid import extended_gcd


class DiophantineFamily(NamedTuple):
    x: int
    y: int
    dx: int
    dy: int
    all_pairs: bool


def solve_diophantine(a: int, b: int, c: int) -> DiophantineFamily | None:
    if a == b == 0:
        return DiophantineFamily(0, 0, 0, 0, True) if c == 0 else None
    gcd, x, y = extended_gcd(a, b)
    scale, remainder = divmod(c, gcd)
    if remainder != 0:
        return None
    return DiophantineFamily(x * scale, y * scale, b // gcd, -(a // gcd), False)
