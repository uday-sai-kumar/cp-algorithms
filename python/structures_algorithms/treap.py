"""Randomized ordered set with zero-based selection by rank."""

from __future__ import annotations

from random import Random


class _Node:
    def __init__(self, key: int, priority: int) -> None:
        self.key = key
        self.priority = priority
        self.size = 1
        self.left: _Node | None = None
        self.right: _Node | None = None


def _size(node: _Node | None) -> int:
    return node.size if node else 0


def _refresh(node: _Node) -> None:
    node.size = 1 + _size(node.left) + _size(node.right)


def _join(left: _Node | None, right: _Node | None) -> _Node | None:
    if left is None:
        return right
    if right is None:
        return left
    if left.priority > right.priority:
        left.right = _join(left.right, right)
        _refresh(left)
        return left
    right.left = _join(left, right.left)
    _refresh(right)
    return right


class TreapSet:
    def __init__(self, seed: int = 1) -> None:
        self._root: _Node | None = None
        self._random = Random(seed)

    def __len__(self) -> int:
        return _size(self._root)

    def __contains__(self, key: int) -> bool:
        node = self._root
        while node is not None and node.key != key:
            node = node.left if key < node.key else node.right
        return node is not None

    def insert(self, key: int) -> bool:
        self._root, inserted = self._insert(self._root, key)
        return inserted

    def _insert(self, node: _Node | None, key: int) -> tuple[_Node, bool]:
        if node is None:
            return _Node(key, self._random.getrandbits(64)), True
        if node.key == key:
            return node, False
        if key < node.key:
            node.left, inserted = self._insert(node.left, key)
            if node.left.priority > node.priority:
                child = node.left
                node.left, child.right = child.right, node
                _refresh(node)
                node = child
        else:
            node.right, inserted = self._insert(node.right, key)
            if node.right.priority > node.priority:
                child = node.right
                node.right, child.left = child.left, node
                _refresh(node)
                node = child
        _refresh(node)
        return node, inserted

    def erase(self, key: int) -> bool:
        self._root, erased = self._erase(self._root, key)
        return erased

    def _erase(self, node: _Node | None, key: int) -> tuple[_Node | None, bool]:
        if node is None:
            return None, False
        if node.key == key:
            return _join(node.left, node.right), True
        if key < node.key:
            node.left, erased = self._erase(node.left, key)
        else:
            node.right, erased = self._erase(node.right, key)
        _refresh(node)
        return node, erased

    # docs:begin select-by-rank-iterative
    def kth(self, rank: int) -> int:
        if not 0 <= rank < len(self):
            raise IndexError("invalid rank")
        node = self._root
        while node is not None:
            smaller = _size(node.left)
            if rank == smaller:
                return node.key
            if rank < smaller:
                node = node.left
            else:
                rank -= smaller + 1
                node = node.right
        raise RuntimeError("inconsistent treap size")
    # docs:end select-by-rank-iterative

    # docs:begin select-by-rank-recursive
    def kth_recursive(self, rank: int) -> int:
        if not 0 <= rank < len(self):
            raise IndexError("invalid rank")

        def select(node: _Node | None, rank: int) -> int:
            if node is None:
                raise RuntimeError("inconsistent treap size")
            smaller = _size(node.left)
            if rank == smaller:
                return node.key
            if rank < smaller:
                return select(node.left, rank)
            return select(node.right, rank - smaller - 1)

        return select(self._root, rank)
    # docs:end select-by-rank-recursive
