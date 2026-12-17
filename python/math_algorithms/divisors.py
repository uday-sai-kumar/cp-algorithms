"""Positive-integer factorization and multiplicative functions."""


def factor_trial(n: int) -> list[tuple[int, int]]:
    if n <= 0:
        raise ValueError("factorization requires a positive integer")
    factors = []
    p = 2
    while p * p <= n:
        if n % p == 0:
            exponent = 0
            while n % p == 0:
                n //= p
                exponent += 1
            factors.append((p, exponent))
        p += 1 if p == 2 else 2
    if n > 1:
        factors.append((n, 1))
    return factors


def totient(n: int) -> int:
    answer = n
    for prime, _ in factor_trial(n):
        answer -= answer // prime
    return answer


def divisor_count(n: int) -> int:
    answer = 1
    for _, exponent in factor_trial(n):
        answer *= exponent + 1
    return answer


def divisor_sum(n: int) -> int:
    answer = 1
    for prime, exponent in factor_trial(n):
        answer *= (prime ** (exponent + 1) - 1) // (prime - 1)
    return answer
