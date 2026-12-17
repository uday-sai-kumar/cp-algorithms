"""Eratosthenes and the linear smallest-prime-factor sieve."""

from math import isqrt


def prime_sieve(limit: int) -> list[bool]:
    if limit < 0:
        raise ValueError("negative sieve limit")
    prime = [False] * min(limit + 1, 2) + [True] * max(limit - 1, 0)
    for p in range(2, isqrt(limit) + 1):
        if prime[p]:
            for composite in range(p * p, limit + 1, p):
                prime[composite] = False
    return prime


def smallest_prime_factors(limit: int) -> list[int]:
    if limit < 0:
        raise ValueError("negative sieve limit")
    factor = [0] * (limit + 1)
    primes = []
    for i in range(2, limit + 1):
        if factor[i] == 0:
            factor[i] = i
            primes.append(i)
        for p in primes:
            if p > factor[i] or i * p > limit:
                break
            factor[i * p] = p
    return factor
