"""Exact binomial and Catalan numbers, valuations, and prime factorial tables."""

from .primality import is_prime_u64


def binomial(n: int, k: int) -> int:
    if n < 0 or k < 0:
        raise ValueError("binomial arguments must be nonnegative")
    if k > n:
        return 0
    k = min(k, n - k)
    answer = 1
    for i in range(1, k + 1):
        answer = answer * (n - k + i) // i
    return answer


def catalan(n: int) -> int:
    if n < 0:
        raise ValueError("negative Catalan index")
    return binomial(2 * n, n) // (n + 1)


def factorial_prime_power(n: int, prime: int) -> int:
    if n < 0 or not is_prime_u64(prime):
        raise ValueError("need nonnegative n and unsigned 64-bit prime")
    exponent = 0
    while n:
        n //= prime
        exponent += n
    return exponent


class PrimeBinomial:
    def __init__(self, limit: int, prime: int) -> None:
        if not 0 <= limit < prime or not is_prime_u64(prime):
            raise ValueError("need prime modulus and 0 <= limit < modulus")
        self._prime = prime
        self._factorial = [1] * (limit + 1)
        self._inverse = [1] * (limit + 1)
        for i in range(1, limit + 1):
            self._factorial[i] = self._factorial[i - 1] * i % prime
        self._inverse[limit] = pow(self._factorial[limit], prime - 2, prime)
        for i in range(limit, 0, -1):
            self._inverse[i - 1] = self._inverse[i] * i % prime

    def choose(self, n: int, k: int) -> int:
        if not 0 <= n < len(self._factorial):
            raise IndexError("factorial table")
        if not 0 <= k <= n:
            return 0
        return (self._factorial[n] * self._inverse[k] *
                self._inverse[n - k]) % self._prime
