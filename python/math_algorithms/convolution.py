"""Radix-two FFT for real coefficients and exact NTT modulo 998244353."""

from cmath import exp
from math import pi

NTT_MODULUS = 998244353


def _bit_reverse(values: list) -> None:
    reverse = 0
    n = len(values)
    for i in range(1, n):
        bit = n >> 1
        while reverse & bit:
            reverse ^= bit
            bit >>= 1
        reverse ^= bit
        if i < reverse:
            values[i], values[reverse] = values[reverse], values[i]


def _fft(values: list[complex], inverse: bool) -> None:
    _bit_reverse(values)
    n = len(values)
    half = 1
    while half < n:
        root = exp((-1j if inverse else 1j) * pi / half)
        for block in range(0, n, 2 * half):
            factor = 1 + 0j
            for a in range(block, block + half):
                b = a + half
                other = factor * values[b]
                values[a], values[b] = values[a] + other, values[a] - other
                factor *= root
        half *= 2
    if inverse:
        for i in range(n):
            values[i] /= n


def _ntt(values: list[int], inverse: bool) -> None:
    _bit_reverse(values)
    modulus = NTT_MODULUS
    n = len(values)
    half = 1
    while half < n:
        exponent = (modulus - 1) // (2 * half)
        root = pow(3, -exponent if inverse else exponent, modulus)
        for block in range(0, n, 2 * half):
            factor = 1
            for a in range(block, block + half):
                b = a + half
                other = factor * values[b] % modulus
                values[a], values[b] = (values[a] + other) % modulus, (values[a] - other) % modulus
                factor = factor * root % modulus
        half *= 2
    if inverse:
        scale = pow(n, -1, modulus)
        for i in range(n):
            values[i] = values[i] * scale % modulus


def convolution_fft(a: list[float], b: list[float]) -> list[float]:
    if not a or not b:
        return []
    count = len(a) + len(b) - 1
    size = 1 << (count - 1).bit_length()
    left = [complex(value) for value in a] + [0j] * (size - len(a))
    right = [complex(value) for value in b] + [0j] * (size - len(b))
    _fft(left, False)
    _fft(right, False)
    for i in range(size):
        left[i] *= right[i]
    _fft(left, True)
    return [value.real for value in left[:count]]


def convolution_ntt(a: list[int], b: list[int]) -> list[int]:
    if not a or not b:
        return []
    count = len(a) + len(b) - 1
    if count > 1 << 23:
        raise ValueError("NTT transform too large for 998244353")
    size = 1 << (count - 1).bit_length()
    modulus = NTT_MODULUS
    left = [value % modulus for value in a] + [0] * (size - len(a))
    right = [value % modulus for value in b] + [0] * (size - len(b))
    _ntt(left, False)
    _ntt(right, False)
    for i in range(size):
        left[i] = left[i] * right[i] % modulus
    _ntt(left, True)
    return left[:count]
