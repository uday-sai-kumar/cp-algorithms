"""Substring recognition and distinct substring counts over lowercase ASCII."""


def _letter(char: str) -> int:
    code = ord(char) - ord("a")
    if not 0 <= code < 26:
        raise ValueError("expected a-z")
    return code


class _State:
    def __init__(self, length: int = 0) -> None:
        self.next = [-1] * 26
        self.link = -1
        self.length = length


class SuffixAutomaton:
    def __init__(self, text: str) -> None:
        self._states = [_State()]
        self._last = 0
        for char in text:
            self._add(_letter(char))

    def _add(self, letter: int) -> None:
        states = self._states
        current = len(states)
        new = _State(states[self._last].length + 1)
        states.append(new)
        predecessor = self._last
        while predecessor >= 0 and states[predecessor].next[letter] < 0:
            states[predecessor].next[letter] = current
            predecessor = states[predecessor].link
        if predecessor < 0:
            new.link = 0
        else:
            target = states[predecessor].next[letter]
            length = states[predecessor].length + 1
            if length == states[target].length:
                new.link = target
            else:
                clone = len(states)
                shortened = _State(length)
                shortened.next = states[target].next.copy()
                shortened.link = states[target].link
                states.append(shortened)
                while predecessor >= 0 and states[predecessor].next[letter] == target:
                    states[predecessor].next[letter] = clone
                    predecessor = states[predecessor].link
                new.link = states[target].link = clone
        self._last = current

    def contains(self, word: str) -> bool:
        state = 0
        for char in word:
            state = self._states[state].next[_letter(char)]
            if state < 0:
                return False
        return True

    def distinct_substring_count(self) -> int:
        return sum(state.length - self._states[state.link].length
                   for state in self._states[1:])
