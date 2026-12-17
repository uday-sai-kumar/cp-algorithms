"""Modular inversion, linear congruences, and generalized CRT."""

from .euclid import extended_gcd, gcd_euclid


def mod_inverse(value: int, modulus: int) -> int | None:
    if modulus <= 0:
        raise ValueError("modulus must be positive")
    gcd, coefficient, _ = extended_gcd(value, modulus)
    return coefficient % modulus if gcd == 1 else None


def linear_congruence(a: int, b: int, modulus: int) -> tuple[int, int] | None:
    """Solve a*x = b (mod modulus); return residue and period."""
    if modulus <= 0:
        raise ValueError("modulus must be positive")
    gcd = gcd_euclid(a, modulus)
    if b % gcd:
        return None
    reduced = modulus // gcd
    _, inverse, _ = extended_gcd(a // gcd, reduced)
    return (b // gcd * inverse) % reduced, reduced


def crt_pair(a: tuple[int, int], b: tuple[int, int]) -> tuple[int, int] | None:
    """Combine two (residue, modulus) pairs, or return None."""
    a_residue, a_modulus = a
    b_residue, b_modulus = b
    if min(a_modulus, b_modulus) <= 0:
        raise ValueError("moduli must be positive")
    a_residue %= a_modulus
    gcd, coefficient, _ = extended_gcd(a_modulus, b_modulus)
    delta = b_residue - a_residue
    if delta % gcd:
        return None
    reduced = b_modulus // gcd
    step = (delta // gcd * coefficient) % reduced
    return a_residue + a_modulus * step, a_modulus * reduced
