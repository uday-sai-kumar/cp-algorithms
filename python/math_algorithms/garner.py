"""Garner reconstruction evaluated modulo a caller-chosen modulus."""

from .congruences import mod_inverse


def garner_mod(equations: list[tuple[int, int]], output_modulus: int) -> int:
    if output_modulus <= 0:
        raise ValueError("output modulus must be positive")
    digits = []
    for residue, modulus in equations:
        if modulus <= 1:
            raise ValueError("input moduli must exceed one")
        current, weight = 0, 1
        for digit, (_, earlier_modulus) in zip(digits, equations):
            current = (current + weight * digit) % modulus
            weight = weight * earlier_modulus % modulus
        inverse = mod_inverse(weight, modulus)
        if inverse is None:
            raise ValueError("input moduli must be pairwise coprime")
        digits.append((residue - current) * inverse % modulus)
    answer = 0
    for i in range(len(digits) - 1, -1, -1):
        answer = (answer * equations[i][1] + digits[i]) % output_modulus
    return answer
