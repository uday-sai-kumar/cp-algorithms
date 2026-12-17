"""Inclusion–exclusion, cyclic Burnside counting, and stars and bars."""

from dataclasses import dataclass
from math import gcd

from .combinatorial_counts import binomial
from .congruences import mod_inverse


def _normalize_divisors(limit: int, divisors: list[int]) -> list[int]:
    if limit < 0 or any(d <= 0 for d in divisors):
        raise ValueError("need a nonnegative limit and positive divisors")
    return sorted(set(divisors))


# docs:begin inclusion-exclusion-recursive
def count_multiples(limit: int, divisors: list[int]) -> int:
    values = _normalize_divisors(limit, divisors)

    def count(base: int, start: int) -> int:
        result = 0
        for i in range(start, len(values)):
            divisor = values[i]
            multiple = base // gcd(base, divisor) * divisor
            if multiple <= limit:
                result += limit // multiple - count(multiple, i + 1)
        return result

    return count(1, 0)
# docs:end inclusion-exclusion-recursive


# docs:begin inclusion-exclusion-iterative
@dataclass
class _MultiplesFrame:
    lcm: int
    next_divisor: int
    covered: int = 0


def count_multiples_iterative(limit: int, divisors: list[int]) -> int:
    values = _normalize_divisors(limit, divisors)
    pending = [_MultiplesFrame(1, 0)]
    while True:
        frame = pending[-1]
        if frame.next_divisor == len(values):
            completed = pending.pop()
            if not pending:
                return completed.covered
            pending[-1].covered += limit // completed.lcm - completed.covered
            continue
        divisor = values[frame.next_divisor]
        frame.next_divisor += 1
        factor = divisor // gcd(frame.lcm, divisor)
        if factor <= limit // frame.lcm:
            pending.append(_MultiplesFrame(frame.lcm * factor, frame.next_divisor))
# docs:end inclusion-exclusion-iterative


def rotational_necklaces(beads: int, colors: int, modulus: int) -> int:
    if beads <= 0 or colors < 0 or modulus <= 0:
        raise ValueError("need positive bead count and modulus, nonnegative colors")
    inverse = mod_inverse(beads, modulus)
    if inverse is None:
        raise ValueError("bead count must be invertible modulo modulus")
    fixed_sum = 0
    for shift in range(beads):
        fixed_sum = (fixed_sum + pow(colors, gcd(beads, shift), modulus)) % modulus
    return fixed_sum * inverse % modulus


def weak_compositions(total: int, bins: int) -> int:
    if total < 0 or bins < 0:
        raise ValueError("total and bin count must be nonnegative")
    if not bins:
        return int(total == 0)
    return binomial(total + bins - 1, bins - 1)


def positive_compositions(total: int, bins: int) -> int:
    if total < 0 or bins < 0:
        raise ValueError("total and bin count must be nonnegative")
    return 0 if total < bins else weak_compositions(total - bins, bins)
