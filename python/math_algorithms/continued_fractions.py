"""Simple continued fractions of nonnegative rationals and their convergents."""


def continued_fraction(numerator: int, denominator: int) -> list[int]:
    if numerator < 0 or denominator <= 0:
        raise ValueError("need nonnegative numerator and positive denominator")
    terms = []
    while denominator:
        term, remainder = divmod(numerator, denominator)
        terms.append(term)
        numerator, denominator = denominator, remainder
    return terms


def convergents(terms: list[int]) -> list[tuple[int, int]]:
    if not terms or terms[0] < 0 or any(term <= 0 for term in terms[1:]):
        raise ValueError("expected a nonnegative first term and positive later terms")
    result = []
    p2, p1, q2, q1 = 0, 1, 1, 0
    for term in terms:
        p, q = term * p1 + p2, term * q1 + q2
        result.append((p, q))
        p2, p1, q2, q1 = p1, p, q1, q
    return result
