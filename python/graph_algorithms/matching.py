"""Kuhn augmenting paths for maximum bipartite matching."""

from collections.abc import Sequence
from typing import NamedTuple


class BipartiteMatching(NamedTuple):
    left_to_right: list[int]
    right_to_left: list[int]


# docs:begin kuhn-iterative
def maximum_bipartite_matching(
    adjacency: Sequence[Sequence[int]], right_count: int
) -> BipartiteMatching:
    """Return partner indices on both sides, with -1 for unmatched vertices."""
    if right_count < 0:
        raise ValueError("negative right-side size")
    left_count = len(adjacency)
    left_to_right = [-1] * left_count
    right_to_left = [-1] * right_count
    seen = [-1] * left_count
    parent = [(-1, -1)] * left_count
    for root in range(left_count):
        seen[root] = root
        stack = [root]
        augmented = False
        while stack and not augmented:
            left = stack.pop()
            for right in adjacency[left]:
                if not 0 <= right < right_count:
                    raise IndexError("neighbor is outside the right side")
                partner = right_to_left[right]
                if partner == -1:
                    while True:
                        left_to_right[left] = right
                        right_to_left[right] = left
                        if left == root:
                            break
                        left, right = parent[left]
                    augmented = True
                    break
                if seen[partner] != root:
                    seen[partner] = root
                    parent[partner] = (left, right)
                    stack.append(partner)
    return BipartiteMatching(left_to_right, right_to_left)
# docs:end kuhn-iterative


# docs:begin kuhn-recursive
def maximum_bipartite_matching_recursive(
    adjacency: Sequence[Sequence[int]], right_count: int
) -> BipartiteMatching:
    """Find maximum bipartite matching using recursive augmenting paths."""
    if right_count < 0:
        raise ValueError("negative right-side size")
    left_to_right = [-1] * len(adjacency)
    right_to_left = [-1] * right_count
    seen = [-1] * len(adjacency)

    def augment(left: int, root: int) -> bool:
        seen[left] = root
        for right in adjacency[left]:
            if not 0 <= right < right_count:
                raise IndexError("neighbor is outside the right side")
            partner = right_to_left[right]
            if partner == -1 or (seen[partner] != root and augment(partner, root)):
                left_to_right[left] = right
                right_to_left[right] = left
                return True
        return False

    for root in range(len(adjacency)):
        augment(root, root)
    return BipartiteMatching(left_to_right, right_to_left)
# docs:end kuhn-recursive
