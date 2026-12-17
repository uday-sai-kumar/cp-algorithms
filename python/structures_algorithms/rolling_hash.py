"""Two modular fingerprints per substring of a byte sequence.

Equal fingerprints can collide. Compare original bytes for exact equality.
"""

_BASE = 911_382_323
_MODULI = (1_000_000_007, 1_000_000_009)


class RollingHash:
    def __init__(self, data: bytes) -> None:
        self._prefix = [[0], [0]]
        self._powers = [[1], [1]]
        for byte in data:
            for prefix, powers, modulus in zip(self._prefix, self._powers, _MODULI):
                prefix.append((prefix[-1] * _BASE + byte + 1) % modulus)
                powers.append(powers[-1] * _BASE % modulus)

    def hash(self, left: int, right: int) -> tuple[int, int]:
        if not 0 <= left <= right < len(self._prefix[0]):
            raise IndexError("invalid range")
        first, second = (
            (prefix[right] - prefix[left] * powers[right - left]) % modulus
            for prefix, powers, modulus in zip(self._prefix, self._powers, _MODULI)
        )
        return first, second


def rabin_karp_matches(text: bytes, pattern: bytes) -> list[int]:
    """Verify fingerprint candidates by comparing original bytes."""
    if not pattern:
        return list(range(len(text) + 1))
    if len(pattern) > len(text):
        return []
    text_hash = RollingHash(text)
    target = RollingHash(pattern).hash(0, len(pattern))
    return [
        i for i in range(len(text) - len(pattern) + 1)
        if text_hash.hash(i, i + len(pattern)) == target and text.startswith(pattern, i)
    ]
