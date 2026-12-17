"""Coprime baby-step giant-step discrete logarithm."""

from math import gcd, isqrt


def discrete_log_coprime(base: int, target: int, modulus: int) -> int | None:
    if modulus <= 0:
        raise ValueError("modulus must be positive")
    if modulus == 1:
        return 0
    base %= modulus
    target %= modulus
    if gcd(base, modulus) != 1:
        raise ValueError("base and modulus must be coprime")
    if target == 1:
        return 0
    if gcd(target, modulus) != 1:
        return None
    step = isqrt(modulus - 1) + 1
    baby = {}
    value = 1
    for j in range(step):
        baby.setdefault(value, j)
        value = value * base % modulus
    jump = pow(pow(base, -1, modulus), step, modulus)
    value = target
    for offset in range(0, modulus, step):
        if value in baby and offset + baby[value] < modulus:
            return offset + baby[value]
        value = value * jump % modulus
    return None
