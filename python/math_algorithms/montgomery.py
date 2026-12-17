"""Montgomery reduction with a power-of-two radix."""

_RADIX = 1 << 32
_MASK = _RADIX - 1


class Montgomery32:
    def __init__(self, modulus: int) -> None:
        if not 1 < modulus < 1 << 31 or modulus % 2 == 0:
            raise ValueError("need an odd modulus between 1 and 2^31")
        self._modulus = modulus
        self._negative_inverse = -pow(modulus, -1, _RADIX) & _MASK

    def encode(self, value: int) -> int:
        return value * _RADIX % self._modulus

    def decode(self, value: int) -> int:
        self._check(value)
        return self._reduce(value)

    def multiply(self, a: int, b: int) -> int:
        self._check(a)
        self._check(b)
        return self._reduce(a * b)

    def _check(self, value: int) -> None:
        if not 0 <= value < self._modulus:
            raise ValueError("unreduced Montgomery residue")

    def _reduce(self, value: int) -> int:
        multiplier = (value * self._negative_inverse) & _MASK
        quotient = (value + multiplier * self._modulus) >> 32
        return quotient - self._modulus if quotient >= self._modulus else quotient
