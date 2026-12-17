"""A meldable min-heap using randomized child selection."""

from __future__ import annotations

from random import Random


class _Node:
    def __init__(self, value: int) -> None:
        self.value = value
        self.left: _Node | None = None
        self.right: _Node | None = None


class RandomizedHeap:
    def __init__(self, seed: int = 1) -> None:
        self._root: _Node | None = None
        self._random = Random(seed)

    def __bool__(self) -> bool:
        return self._root is not None

    def minimum(self) -> int:
        if self._root is None:
            raise IndexError("heap is empty")
        return self._root.value

    def push(self, value: int) -> None:
        self._root = self._join(self._root, _Node(value))

    def pop(self) -> int:
        root = self._root
        if root is None:
            raise IndexError("heap is empty")
        self._root = self._join(root.left, root.right)
        return root.value

    def meld(self, other: RandomizedHeap) -> None:
        """Move the other heap's entries into this heap."""
        if self is not other:
            self._root = self._join(self._root, other._root)
            other._root = None

    def meld_iterative(self, other: RandomizedHeap) -> None:
        """Move the other heap's entries into this heap using an explicit path."""
        if self is not other:
            self._root = self._join_iterative(self._root, other._root)
            other._root = None

    # docs:begin heap-join-recursive
    def _join(self, a: _Node | None, b: _Node | None) -> _Node | None:
        if a is None:
            return b
        if b is None:
            return a
        if a.value > b.value:
            a, b = b, a
        if self._random.getrandbits(1):
            a.left = self._join(a.left, b)
        else:
            a.right = self._join(a.right, b)
        return a
    # docs:end heap-join-recursive

    # docs:begin heap-join-iterative
    def _join_iterative(self, a: _Node | None, b: _Node | None) -> _Node | None:
        path: list[tuple[_Node, bool]] = []
        while a is not None and b is not None:
            if a.value > b.value:
                a, b = b, a
            use_left = bool(self._random.getrandbits(1))
            path.append((a, use_left))
            a = a.left if use_left else a.right

        root = a if a is not None else b
        for node, use_left in reversed(path):
            if use_left:
                node.left = root
            else:
                node.right = root
            root = node
        return root
    # docs:end heap-join-iterative
