"""p-adic factorial unit residues and Legendre valuations."""

from .primality import is_prime_u64


class PrimeFactorial:
    def __init__(self, prime: int) -> None:
        if not is_prime_u64(prime):
            raise ValueError("modulus must be prime")
        self._prime = prime
        self._factorial = [1] * prime
        for i in range(1, prime):
            self._factorial[i] = self._factorial[i - 1] * i % prime

    def unit(self, n: int) -> int:
        if n < 0:
            raise ValueError("factorial index must be nonnegative")
        result = 1
        while n:
            n, remainder = divmod(n, self._prime)
            result = result * self._factorial[remainder] % self._prime
            if n & 1:
                result = self._prime - result
        return result

    def exponent(self, n: int) -> int:
        if n < 0:
            raise ValueError("factorial index must be nonnegative")
        result = 0
        while n:
            n //= self._prime
            result += n
        return result
