"""Running minima for a stack and a FIFO queue built from two stacks."""


class MinStack:
    def __init__(self) -> None:
        self._entries: list[tuple[int, int]] = []

    def __bool__(self) -> bool:
        return bool(self._entries)

    def push(self, value: int) -> None:
        minimum = min(value, self.minimum()) if self else value
        self._entries.append((value, minimum))

    def top(self) -> int:
        return self._entries[-1][0]

    def pop(self) -> int:
        return self._entries.pop()[0]

    def minimum(self) -> int:
        return self._entries[-1][1]


class MinQueue:
    def __init__(self) -> None:
        self._incoming = MinStack()
        self._outgoing = MinStack()

    def __bool__(self) -> bool:
        return bool(self._incoming or self._outgoing)

    def push(self, value: int) -> None:
        self._incoming.push(value)

    def _refill(self) -> None:
        if self._outgoing:
            return
        while self._incoming:
            self._outgoing.push(self._incoming.top())
            self._incoming.pop()

    def front(self) -> int:
        self._refill()
        return self._outgoing.top()

    def pop(self) -> int:
        self._refill()
        return self._outgoing.pop()

    def minimum(self) -> int:
        if not self._incoming:
            return self._outgoing.minimum()
        if not self._outgoing:
            return self._incoming.minimum()
        return min(self._incoming.minimum(), self._outgoing.minimum())
