import random
import unittest

from graph_algorithms.advanced_rmq import (
    FarachColtonBenderLca, LinearRangeMinimum, PlusMinusOneRmq,
)
from graph_algorithms.lowlink import bridges_and_cut_vertices
from graph_algorithms.online_bridges import OnlineBridges
from graph_algorithms.tree import EulerTourLca, LowestCommonAncestor
from graph_algorithms.tree_structures import (
    HeavyLightDecomposition, centroid_decomposition, tarjan_offline_lca,
)


class AdvancedGraphTests(unittest.TestCase):
    def test_batched_and_constant_time_lca(self):
        rng = random.Random(81)
        for n in range(1, 57):
            edges = [(i, rng.randrange(i)) for i in range(1, n)]
            root = rng.randrange(n)
            reference = LowestCommonAncestor(n, edges, root)
            recursive = LowestCommonAncestor(n, edges, root, recursive=True)
            euler = EulerTourLca(n, edges, root, recursive=True)
            fast = FarachColtonBenderLca(n, edges, root)
            queries = [(rng.randrange(n), rng.randrange(n)) for _ in range(60)]
            expected = [reference.lca(a, b) for a, b in queries]
            self.assertEqual(tarjan_offline_lca(n, edges, queries, root), expected)
            self.assertEqual(tarjan_offline_lca(n, edges, queries, root, recursive=True), expected)
            self.assertEqual([recursive.lca(a, b) for a, b in queries], expected)
            self.assertEqual([euler.lca(a, b) for a, b in queries], expected)
            for a, b in queries:
                self.assertEqual(recursive.distance(a, b), reference.distance(a, b))
                self.assertEqual(recursive.kth_ancestor(a, b), reference.kth_ancestor(a, b))
            self.assertEqual([fast.lca(a, b) for a, b in queries], expected)

    def test_linear_rmq_and_ties(self):
        rng = random.Random(82)
        for n in [1, 2, 7, 15, 16, 70, 255, 256, 257, 1025]:
            walk = [0]
            for _ in range(n - 1):
                walk.append(walk[-1] + rng.choice((-1, 1)))
            values = [rng.randrange(15) for _ in range(n)]
            for data, table in ((walk, PlusMinusOneRmq(walk)), (values, LinearRangeMinimum(values))):
                for _ in range(80):
                    left = rng.randrange(n)
                    right = rng.randrange(left + 1, n + 1)
                    self.assertEqual(table.minimum_index(left, right),
                                     min(range(left, right), key=data.__getitem__))
        self.assertEqual(LinearRangeMinimum([1] * 5000).minimum_index(121, 4910), 121)
        with self.assertRaises(ValueError):
            PlusMinusOneRmq([0, 0])

    def test_centroid_tree_balance(self):
        rng = random.Random(83)
        self.assertEqual(centroid_decomposition(0, []), [])
        self.assertEqual(centroid_decomposition(0, [], recursive=True), [])
        for n in range(1, 41):
            edges = [(i, rng.randrange(i)) for i in range(1, n)]
            parent = centroid_decomposition(n, edges)
            self.assertEqual(parent, centroid_decomposition(n, edges, recursive=True))
            self.assertEqual(parent.count(-1), 1)
            tree = [[] for _ in range(n)]
            for a, b in edges:
                tree[a].append(b)
                tree[b].append(a)
            children = [[] for _ in range(n)]
            for vertex, up in enumerate(parent):
                if up >= 0:
                    children[up].append(vertex)
            for center in range(n):
                component = [center]
                for vertex in component:
                    component.extend(children[vertex])
                remaining = set(component) - {center}
                while remaining:
                    branch = [remaining.pop()]
                    for vertex in branch:
                        for neighbor in tree[vertex]:
                            if neighbor in remaining:
                                remaining.remove(neighbor)
                                branch.append(neighbor)
                    self.assertLessEqual(2 * len(branch), len(component))

    def test_ordered_heavy_light_segments_and_subtrees(self):
        rng = random.Random(84)
        for n in range(1, 31):
            parent = [0] + [rng.randrange(vertex) for vertex in range(1, n)]
            edges = [(v, parent[v]) for v in range(1, n)]
            hld = HeavyLightDecomposition(n, edges)
            recursive = HeavyLightDecomposition(n, edges, recursive=True)
            reference = LowestCommonAncestor(n, edges)
            self.assertEqual({hld.vertex_at(i) for i in range(n)}, set(range(n)))
            for vertex in range(n):
                left, right = hld.subtree_range(vertex)
                self.assertEqual(recursive.subtree_range(vertex), (left, right))
                self.assertEqual(recursive.vertex_at(vertex), hld.vertex_at(vertex))
                expected = {v for v in range(n) if reference.lca(v, vertex) == vertex}
                self.assertEqual({hld.vertex_at(i) for i in range(left, right)}, expected)
            for _ in range(60):
                a, b = rng.randrange(n), rng.randrange(n)
                self.assertEqual(recursive.path_segments(a, b), hld.path_segments(a, b))
                ancestor = reference.lca(a, b)
                first, second = [], []
                while a != ancestor:
                    first.append(a)
                    a = parent[a]
                while b != ancestor:
                    second.append(b)
                    b = parent[b]
                expected = first + [ancestor] + second[::-1]
                actual = []
                for left, right, reverse in hld.path_segments(first[0] if first else ancestor,
                                                             second[0] if second else ancestor):
                    index = range(left, right)
                    actual.extend(hld.vertex_at(i) for i in (reversed(index) if reverse else index))
                self.assertEqual(actual, expected)

    def test_online_bridges_against_static_lowlink(self):
        rng = random.Random(85)
        for n in range(1, 28):
            online = OnlineBridges(n)
            edges = []
            for _ in range(65):
                a, b = rng.randrange(n), rng.randrange(n)
                edges.append((a, b))
                self.assertEqual(online.add_edge(a, b),
                                 len(bridges_and_cut_vertices(n, edges).bridge_ids))
                self.assertEqual(online.bridge_count(), len(bridges_and_cut_vertices(n, edges).bridge_ids))


if __name__ == "__main__":
    unittest.main()
