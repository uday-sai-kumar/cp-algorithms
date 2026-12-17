"""Lowercase ASCII multi-pattern search with overlapping matches."""

from collections import deque
from collections.abc import Sequence


def _letter(char: str) -> int:
    code = ord(char) - ord("a")
    if not 0 <= code < 26:
        raise ValueError("expected a-z")
    return code


class _Node:
    def __init__(self) -> None:
        self.next = [0] * 26
        self.failure = 0
        self.output_link = 0
        self.terminal: list[int] = []


class AhoCorasick:
    def __init__(self, patterns: Sequence[str]) -> None:
        self._nodes = [_Node()]
        self._lengths = [len(pattern) for pattern in patterns]
        for index, pattern in enumerate(patterns):
            if not pattern:
                raise ValueError("empty pattern")
            state = 0
            for char in pattern:
                letter = _letter(char)
                if not self._nodes[state].next[letter]:
                    self._nodes[state].next[letter] = len(self._nodes)
                    self._nodes.append(_Node())
                state = self._nodes[state].next[letter]
            self._nodes[state].terminal.append(index)
        self._build()

    def _build(self) -> None:
        pending = deque(child for child in self._nodes[0].next if child)
        while pending:
            state = self._nodes[pending.popleft()]
            suffix = self._nodes[state.failure]
            for letter, target in enumerate(state.next):
                fallback = suffix.next[letter]
                if target == 0:
                    state.next[letter] = fallback
                    continue
                child, tail = self._nodes[target], self._nodes[fallback]
                child.failure = fallback
                child.output_link = fallback if tail.terminal else tail.output_link
                pending.append(target)

    def matches(self, text: str) -> list[tuple[int, int]]:
        """List (start, original pattern index) in order of ending position."""
        result: list[tuple[int, int]] = []
        state = 0
        for i, char in enumerate(text):
            state = self._nodes[state].next[_letter(char)]
            output = state
            while output:
                node = self._nodes[output]
                result.extend((i + 1 - self._lengths[j], j) for j in node.terminal)
                output = node.output_link
        return result
