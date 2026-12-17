"""Truncated formal series inversion modulo the fixed NTT prime."""

from .convolution import NTT_MODULUS, convolution_ntt


def power_series_inverse(coefficients: list[int], terms: int) -> list[int]:
    if not 0 <= terms <= 1 << 22:
        raise ValueError("invalid power series precision")
    if terms == 0:
        return []
    p = NTT_MODULUS
    if not coefficients or coefficients[0] % p == 0:
        raise ValueError("nonzero constant term required")
    inverse = [pow(coefficients[0], -1, p)]
    while len(inverse) < terms:
        length = min(terms, 2 * len(inverse))
        product = convolution_ntt(coefficients[:length], inverse)[:length]
        correction = [(-value) % p for value in product]
        correction += [0] * (length - len(correction))
        correction[0] = (correction[0] + 2) % p
        inverse = convolution_ntt(inverse, correction)[:length]
    return inverse
