"""Primitive roots and one discrete root over a prime field."""

from .congruences import linear_congruence
from .discrete_log import discrete_log_coprime
from .divisors import factor_trial
from .primality import is_prime_u64


def primitive_root_prime(prime: int) -> int:
    if not is_prime_u64(prime):
        raise ValueError("modulus must be prime")
    if prime == 2:
        return 1
    factors = factor_trial(prime - 1)
    for candidate in range(2, prime):
        if all(pow(candidate, (prime - 1) // p, prime) != 1 for p, _ in factors):
            return candidate
    raise RuntimeError("prime field must have a generator")


def discrete_root_prime(exponent: int, value: int, prime: int) -> int | None:
    if exponent <= 0 or not is_prime_u64(prime):
        raise ValueError("need positive exponent and prime modulus")
    if value % prime == 0:
        return 0
    generator = primitive_root_prime(prime)
    logarithm = discrete_log_coprime(generator, value, prime)
    if logarithm is None:
        return None
    answer = linear_congruence(exponent, logarithm, prime - 1)
    return None if answer is None else pow(generator, answer[0], prime)
