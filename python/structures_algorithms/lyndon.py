"""Duval factorization and lexicographically smallest cyclic rotation."""


def _scan(text: str, begin: int) -> tuple[int, int]:
    probe, compared = begin + 1, begin
    while probe < len(text) and text[compared] <= text[probe]:
        compared = begin if text[compared] < text[probe] else compared + 1
        probe += 1
    return compared, probe - compared


def lyndon_factors(text: str) -> list[tuple[int, int]]:
    """Return half-open spans of the nonincreasing Lyndon factors."""
    spans = []
    begin = 0
    while begin < len(text):
        compared, width = _scan(text, begin)
        while begin <= compared:
            spans.append((begin, begin + width))
            begin += width
    return spans


def minimum_rotation(text: str) -> int:
    doubled = text + text
    best = begin = 0
    while begin < len(text):
        best = begin
        compared, width = _scan(doubled, begin)
        while begin <= compared:
            begin += width
    return best
