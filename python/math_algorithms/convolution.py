"""Radix-two FFT for real coefficients and exact NTT modulo 998244353."""

from cmath import exp
from collections.abc import Callable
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


# docs:begin fft-transform-iterative
def _fft(values: list[complex], inverse: bool) -> None:
    n = len(values)
    if n <= 1:
        return
    if n & (n - 1):
        raise ValueError("FFT length must be a power of two")
    _bit_reverse(values)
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


# docs:end fft-transform-iterative


# docs:begin fft-transform-recursive
def _fft_recursive(values: list[complex], inverse: bool) -> None:
    n = len(values)
    if n <= 1:
        return
    if n & (n - 1):
        raise ValueError("FFT length must be a power of two")
    work = [0j] * n

    def transform(source: int, stride: int, output: int, width: int) -> None:
        if width == 1:
            work[output] = values[source]
            return
        half = width // 2
        transform(source, 2 * stride, output, half)
        transform(source + stride, 2 * stride, output + half, half)
        root = exp((-1j if inverse else 1j) * pi / half)
        factor = 1 + 0j
        for j in range(half):
            a, b = output + j, output + j + half
            other = factor * work[b]
            work[a], work[b] = work[a] + other, work[a] - other
            factor *= root

    transform(0, 1, 0, n)
    if inverse:
        for i in range(n):
            work[i] /= n
    values[:] = work
# docs:end fft-transform-recursive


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


def _convolution_fft(
    a: list[float], b: list[float], transform: Callable[[list[complex], bool], None]
) -> list[float]:
    if not a or not b:
        return []
    count = len(a) + len(b) - 1
    size = 1 << (count - 1).bit_length()
    left = [complex(value) for value in a] + [0j] * (size - len(a))
    right = [complex(value) for value in b] + [0j] * (size - len(b))
    transform(left, False)
    transform(right, False)
    for i in range(size):
        left[i] *= right[i]
    transform(left, True)
    return [value.real for value in left[:count]]


def convolution_fft(a: list[float], b: list[float]) -> list[float]:
    return _convolution_fft(a, b, _fft)


def convolution_fft_recursive(a: list[float], b: list[float]) -> list[float]:
    return _convolution_fft(a, b, _fft_recursive)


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
