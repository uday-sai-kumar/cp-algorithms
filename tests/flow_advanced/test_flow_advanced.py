import itertools
from pathlib import Path
import random
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "python"))

from graph_algorithms.flow import Dinic
from graph_algorithms.flow_assignment import flow_assignment, flow_assignment_cost
from graph_algorithms.flow_connectivity import edge_connectivity, vertex_connectivity
from graph_algorithms.mpm import mpm_flow
from graph_algorithms.preflow import highest_label_flow, push_relabel_flow


class AdvancedFlow(unittest.TestCase):
    def test_flow_variants_against_cuts(self):
        rng = random.Random(83470)
        for n in range(2, 9):
            for _ in range(100):
                edges = [(rng.randrange(n), rng.randrange(n), rng.randrange(0, 30))
                         for _ in range(rng.randrange(45))]
                source, sink = rng.sample(range(n), 2)
                expected = min(sum(cap for a, b, cap in edges if mask >> a & 1 and not mask >> b & 1)
                               for mask in range(1 << n) if mask >> source & 1 and not mask >> sink & 1)
                network = Dinic(n)
                for a, b, cap in edges:
                    network.add_edge(a, b, cap)
                self.assertEqual(network.max_flow(source, sink), expected)
                for algorithm in (push_relabel_flow, highest_label_flow, mpm_flow):
                    self.assertEqual(algorithm(n, edges, source, sink), expected, algorithm.__name__)
        for algorithm in (push_relabel_flow, highest_label_flow, mpm_flow):
            self.assertEqual(algorithm(2, [(0, 1, 1 << 90)], 0, 1), 1 << 90)
            with self.assertRaises(ValueError):
                algorithm(2, [(0, 1, -1)], 0, 1)

    def test_assignment_against_permutations(self):
        rng = random.Random(834)
        for rows in range(1, 5):
            for cols in range(rows, 6):
                for _ in range(10):
                    cost = [[rng.randrange(-8, 9) for _ in range(cols)] for _ in range(rows)]
                    expected = min((sum(cost[i][v] for i, v in enumerate(p)), p)
                                   for p in itertools.permutations(range(cols), rows))
                    self.assertEqual(flow_assignment_cost(cost), expected[0])
                    actual = flow_assignment(cost)
                    self.assertEqual((actual.cost, tuple(actual.column_for_row)), expected)
        self.assertEqual(flow_assignment([]), (0, []))
        with self.assertRaises(ValueError):
            flow_assignment([[1, 2], [3]])

    def test_connectivity_against_exhaustive_cuts(self):
        rng = random.Random(6540)
        for n in range(2, 8):
            for _ in range(30):
                simple = [e for e in itertools.combinations(range(n), 2) if rng.randrange(2)]
                edges = simple + [e for e in simple if rng.randrange(3) == 0] + [(0, 0)]
                expected_edge = min(sum((mask >> a & 1) != (mask >> b & 1) for a, b in edges)
                                    for mask in range(1, (1 << n) - 1))
                self.assertEqual(edge_connectivity(n, edges), expected_edge)

                def separated(remaining):
                    if len(remaining) <= 1:
                        return True
                    seen = {next(iter(remaining))}
                    while True:
                        old = len(seen)
                        for a, b in simple:
                            if a in remaining and b in remaining and (a in seen or b in seen):
                                seen.update((a, b))
                        if old == len(seen):
                            return old < len(remaining)

                expected_vertex = next(k for k in range(n)
                                       if any(separated(set(range(n)) - set(removed))
                                              for removed in itertools.combinations(range(n), k)))
                self.assertEqual(vertex_connectivity(n, edges), expected_vertex)
        self.assertEqual(edge_connectivity(0, []), 0)
        self.assertEqual(vertex_connectivity(1, [(0, 0)]), 0)
