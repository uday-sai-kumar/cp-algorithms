"""Reusable shift-and-add power queries for odd bases modulo powers of two."""


class FactoredPowerOfTwo:
    def __init__(self, bits: int) -> None:
        if not 3 <= bits <= 64:
            raise ValueError("expected 3 through 64 bits")
        self._bits = bits
        self._mask = (1 << bits) - 1
        modulus = self._mask + 1
        inverse_powers = [0] * bits
        inverse_powers[2] = pow(5, -1, modulus)
        for k in range(3, bits):
            inverse_powers[k] = inverse_powers[k - 1] ** 2 & self._mask
        self._logarithm = [0] * bits
        for k in range(2, bits):
            unit = 1 + (1 << k)
            for j in range(2, bits):
                if unit >> j & 1:
                    unit = unit * inverse_powers[j] & self._mask
                    self._logarithm[k] |= 1 << j

    def power(self, scalar: int, base: int, exponent: int) -> int:
        if base % 2 == 0 or exponent < 0:
            raise ValueError("need an odd base and nonnegative exponent")
        if base & 2:
            base = -base
            if exponent & 1:
                scalar = -scalar
        scalar &= self._mask
        base &= self._mask
        logarithm = 0
        for k in range(2, self._bits):
            if base >> k & 1:
                base = (base + (base << k)) & self._mask
                logarithm -= self._logarithm[k]
        target = logarithm * exponent & self._mask
        for k in range(2, self._bits):
            if target >> k & 1:
                scalar = (scalar + (scalar << k)) & self._mask
                target -= self._logarithm[k]
        return scalar
