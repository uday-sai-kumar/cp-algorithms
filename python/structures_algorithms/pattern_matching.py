"""Prefix borders, Z boxes, and exact KMP matching with overlaps."""


def prefix_function(text: str) -> list[int]:
    prefix = [0] * len(text)
    for i in range(1, len(text)):
        matched = prefix[i - 1]
        while matched and text[i] != text[matched]:
            matched = prefix[matched - 1]
        if text[i] == text[matched]:
            matched += 1
        prefix[i] = matched
    return prefix


def z_function(text: str) -> list[int]:
    lengths = [0] * len(text)
    left = right = 0
    for i in range(1, len(text)):
        length = min(right - i, lengths[i - left]) if i < right else 0
        while i + length < len(text) and text[length] == text[i + length]:
            length += 1
        lengths[i] = length
        if i + length > right:
            left, right = i, i + length
    return lengths


def kmp_matches(text: str, pattern: str) -> list[int]:
    if not pattern:
        return list(range(len(text) + 1))
    prefix = prefix_function(pattern)
    starts, matched = [], 0
    for i, char in enumerate(text):
        while matched and char != pattern[matched]:
            matched = prefix[matched - 1]
        if char == pattern[matched]:
            matched += 1
        if matched == len(pattern):
            starts.append(i + 1 - matched)
            matched = prefix[matched - 1]
    return starts
