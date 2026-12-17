"""Deterministic Miller-Rabin below 2**64."""


def is_prime_u64(n: int) -> bool:
    if not 0 <= n < 2**64:
        raise ValueError("outside the unsigned 64-bit range")
    if n < 2:
        return False
    if n % 2 == 0:
        return n == 2
    twos, odd = 0, n - 1
    while odd % 2 == 0:
        twos += 1
        odd //= 2
    for base in (2, 325, 9375, 28178, 450775, 9780504, 1795265022):
        if base % n == 0:
            continue
        value = pow(base, odd, n)
        if value in (1, n - 1):
            continue
        for _ in range(twos - 1):
            value = value * value % n
            if value == n - 1:
                break
        else:
            return False
    return True
