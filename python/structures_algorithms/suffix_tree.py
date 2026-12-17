"""Ukkonen's online suffix tree with a distinct terminal symbol."""

from dataclasses import dataclass, field


@dataclass
class _Node:
    start: int
    end: int | None = None
    link: int = 0
    suffix: int | None = None
    next: dict[int, int] = field(default_factory=dict)


class UkkonenSuffixTree:
    def __init__(self, data: bytes) -> None:
        self._data = [byte + 1 for byte in data] + [0]
        self._nodes = [_Node(0, 0)]
        self._active_node = self._active_edge = self._active_length = self._remaining = 0
        for pos in range(len(self._data)):
            self._extend(pos)

    def _make(self, start: int, end: int | None = None, suffix: int | None = None) -> int:
        self._nodes.append(_Node(start, end, suffix=suffix))
        return len(self._nodes) - 1

    def _extend(self, pos: int) -> None:
        data, nodes = self._data, self._nodes
        self._remaining += 1
        pending_link = None
        while self._remaining:
            if self._active_length == 0:
                self._active_edge = pos
            active = nodes[self._active_node]
            symbol = data[self._active_edge]
            child_index = active.next.get(symbol)
            if child_index is None:
                active.next[symbol] = self._make(pos, suffix=pos + 1 - self._remaining)
                if pending_link is not None:
                    nodes[pending_link].link = self._active_node
                pending_link = None
            else:
                child = nodes[child_index]
                end = child.end if child.end is not None else pos + 1
                width = end - child.start
                if self._active_length >= width:
                    self._active_edge += width
                    self._active_length -= width
                    self._active_node = child_index
                    continue
                cut = child.start + self._active_length
                if data[cut] == data[pos]:
                    if pending_link is not None:
                        nodes[pending_link].link = self._active_node
                    self._active_length += 1
                    break

                inner_index = self._make(child.start, cut)
                leaf = self._make(pos, suffix=pos + 1 - self._remaining)
                active.next[symbol] = inner_index
                inner = nodes[inner_index]
                inner.next[data[pos]] = leaf
                child.start = cut
                inner.next[data[cut]] = child_index
                if pending_link is not None:
                    nodes[pending_link].link = inner_index
                pending_link = inner_index
            self._remaining -= 1
            if self._active_node == 0 and self._active_length:
                self._active_length -= 1
                self._active_edge = pos + 1 - self._remaining
            elif self._active_node:
                self._active_node = active.link

    def contains(self, pattern: bytes) -> bool:
        node = i = 0
        while i < len(pattern):
            child = self._nodes[node].next.get(pattern[i] + 1)
            if child is None:
                return False
            node = child
            edge = self._nodes[node]
            end = edge.end if edge.end is not None else len(self._data)
            j = edge.start
            while j < end and i < len(pattern):
                if self._data[j] != pattern[i] + 1:
                    return False
                j += 1
                i += 1
        return True

    # docs:begin suffix-order-iterative
    def suffix_order(self) -> list[int]:
        starts, stack = [], [0]
        while stack:
            node = self._nodes[stack.pop()]
            if node.suffix is not None and node.suffix < len(self._data) - 1:
                starts.append(node.suffix)
            stack.extend(node.next[key] for key in sorted(node.next, reverse=True))
        return starts
    # docs:end suffix-order-iterative

    # docs:begin suffix-order-recursive
    def suffix_order_recursive(self) -> list[int]:
        starts: list[int] = []

        def visit(index: int) -> None:
            node = self._nodes[index]
            if node.suffix is not None and node.suffix < len(self._data) - 1:
                starts.append(node.suffix)
            for key in sorted(node.next):
                visit(node.next[key])

        visit(0)
        return starts
    # docs:end suffix-order-recursive
