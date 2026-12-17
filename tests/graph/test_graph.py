import itertools
import random
import unittest
from collections import Counter

from graph_algorithms.directed import (
    TwoSat, find_directed_cycle, find_directed_cycle_recursive, strongly_connected_components,
    strongly_connected_components_recursive, topological_order, topological_order_recursive,
)
from graph_algorithms.flow import Dinic, flow_with_demands
from graph_algorithms.global_min_cut import stoer_wagner_min_cut
from graph_algorithms.kirchhoff import count_spanning_trees
from graph_algorithms.lowlink import (
    bridges_and_cut_vertices, bridges_and_cut_vertices_recursive,
    strong_orientation, strong_orientation_recursive,
)
from graph_algorithms.matching import maximum_bipartite_matching, maximum_bipartite_matching_recursive
from graph_algorithms.optimization import hungarian_assignment, minimum_cost_flow
from graph_algorithms.paths import undirected_euler_trail, undirected_euler_trail_recursive
from graph_algorithms.prufer import prufer_decode, prufer_encode
from graph_algorithms.shortest_paths import (
    bellman_ford, desopo_pape, dijkstra, dijkstra_dense, floyd_warshall,
    negative_cycle_edges, zero_one_bfs,
)
from graph_algorithms.spanning import kruskal_forest, prim_forest, second_best_mst_weight
from graph_algorithms.traversal import (
    bfs, bfs_recursive, bipartite_coloring, bipartite_coloring_recursive,
    connected_components, connected_components_recursive, dfs_iterative, dfs_recursive,
)
from graph_algorithms.tree import EulerTourLca, LowestCommonAncestor


class GraphTests(unittest.TestCase):
    def test_traversals_and_components(self):
        graph = [[1, 2], [3], [3], [], []]
        self.assertEqual(bfs(graph, 0), [0, 1, 1, 2, -1])
        self.assertEqual(bfs_recursive(graph, 0), bfs(graph, 0))
        self.assertEqual(bfs_recursive([[0, 1, 1], [0]], 0), [0, 1])
        self.assertEqual(dfs_iterative(graph, 0), [0, 1, 3, 2])
        self.assertEqual(dfs_recursive(graph, 0), dfs_iterative(graph, 0))
        for search in (bfs, bfs_recursive):
            with self.assertRaises(IndexError):
                search(graph, -1)
        self.assertEqual(connected_components([[1], [0], []]), [[0, 1], [2]])
        self.assertEqual(connected_components_recursive([[1], [0], []]), [[0, 1], [2]])

    def test_topological_and_scc(self):
        graph = [[1, 1, 2], [3], [3], []]
        for sort in (topological_order, topological_order_recursive):
            order = sort(graph)
            self.assertEqual(sorted(order), list(range(len(graph))))
            position = {vertex: index for index, vertex in enumerate(order)}
            self.assertTrue(all(position[u] < position[v] for u, row in enumerate(graph) for v in row))
            self.assertIsNone(sort([[1], [0]]))
            self.assertEqual(sort([]), [])
        for components in (strongly_connected_components, strongly_connected_components_recursive):
            groups = components([[1], [0, 2], [3], [2, 4], []])
            self.assertEqual([set(group) for group in groups], [{0, 1}, {2, 3}, {4}])

    def test_bipartite_coloring_and_cycles(self):
        for color in (bipartite_coloring, bipartite_coloring_recursive):
            self.assertEqual(color([[1], [0], []]), [0, 1, 0])
            self.assertIsNone(color([[1, 2], [0, 2], [0, 1]]))
            self.assertIsNone(color([[0]]))
        for find in (find_directed_cycle, find_directed_cycle_recursive):
            self.assertIsNone(find([[1], []]))
            self.assertEqual(find([[], [2], [3], [1]]), [1, 2, 3, 1])
            self.assertEqual(find([[0]]), [0, 0])

    def test_strong_orientation(self):
        randomizer = random.Random(82)
        for _ in range(120):
            n = randomizer.randrange(1, 7)
            edges = [(randomizer.randrange(n), randomizer.randrange(n))
                     for _ in range(randomizer.randrange(14))]
            orientation = strong_orientation(n, edges)
            self.assertEqual(orientation, strong_orientation_recursive(n, edges))
            graph = [[] for _ in range(n)]
            for a, b in edges:
                graph[a].append(b)
                graph[b].append(a)
            expected = (len(connected_components(graph)) == 1
                        and not bridges_and_cut_vertices(n, edges).bridge_ids)
            self.assertEqual(orientation is not None, expected)
            if orientation is not None:
                directed = [[] for _ in range(n)]
                for (a, b), (source, target) in zip(edges, orientation):
                    self.assertIn((source, target), ((a, b), (b, a)))
                    directed[source].append(target)
                self.assertEqual(len(strongly_connected_components(directed)), 1)

    def test_two_sat_against_exhaustive_assignments(self):
        randomizer = random.Random(51)
        self.assertEqual(TwoSat(0).solve(), [])
        for _ in range(90):
            n = randomizer.randrange(1, 6)
            clauses = [
                (randomizer.randrange(n), randomizer.choice((False, True)),
                 randomizer.randrange(n), randomizer.choice((False, True)))
                for _ in range(randomizer.randrange(13))
            ]
            formula = TwoSat(n)
            for clause in clauses:
                formula.add_clause(*clause)

            def valid(assignment):
                return all(assignment[a] == x or assignment[b] == y for a, x, b, y in clauses)

            expected = any(valid(case) for case in itertools.product((False, True), repeat=n))
            answer = formula.solve()
            self.assertEqual(answer is not None, expected)
            if answer is not None:
                self.assertTrue(valid(answer))

    def test_lowlink_against_removal(self):
        randomizer = random.Random(52)
        for _ in range(100):
            n = randomizer.randrange(1, 8)
            edges = [(randomizer.randrange(n), randomizer.randrange(n))
                     for _ in range(randomizer.randrange(13))]

            def count_components(drop_edge=-1, drop_vertex=-1):
                graph = [[] for _ in range(n)]
                for index, (a, b) in enumerate(edges):
                    if index == drop_edge or drop_vertex in (a, b):
                        continue
                    graph[a].append(b)
                    graph[b].append(a)
                return len(connected_components(graph)) - (drop_vertex != -1)

            baseline = count_components()
            answer = bridges_and_cut_vertices(n, edges)
            self.assertEqual(answer, bridges_and_cut_vertices_recursive(n, edges))
            self.assertEqual(set(answer.bridge_ids),
                             {i for i in range(len(edges)) if count_components(drop_edge=i) > baseline})
            self.assertEqual(set(answer.cut_vertices),
                             {v for v in range(n) if count_components(drop_vertex=v) > baseline})

    def test_euler_and_spanning_forest(self):
        edges = [(0, 1), (0, 1), (1, 1), (1, 2)]
        trail = undirected_euler_trail(4, edges)
        self.assertEqual(trail, undirected_euler_trail_recursive(4, edges))
        edge_counts = Counter(tuple(sorted(edge)) for edge in edges)
        self.assertEqual(edge_counts, Counter(tuple(sorted(edge)) for edge in zip(trail, trail[1:])))
        self.assertIsNone(undirected_euler_trail(4, [(0, 0), (1, 1)]))
        self.assertIsNone(undirected_euler_trail(4, [(0, 1), (0, 2), (0, 3)]))
        self.assertEqual(undirected_euler_trail(1, []), [0])
        self.assertEqual(undirected_euler_trail(0, []), [])
        self.assertIsNone(undirected_euler_trail_recursive(4, [(0, 0), (1, 1)]))
        self.assertIsNone(undirected_euler_trail_recursive(4, [(0, 1), (0, 2), (0, 3)]))
        self.assertEqual(undirected_euler_trail_recursive(0, []), [])
        forest = kruskal_forest(5, [(0, 1, 5), (1, 2, 1), (0, 2, 2), (3, 4, -4), (3, 3, -9)])
        self.assertEqual(forest.total_weight, -1)
        self.assertEqual(forest.edge_ids, [3, 1, 2])
        self.assertEqual(forest.components, 2)
        self.assertEqual(kruskal_forest(0, []).components, 0)

    def test_shortest_paths(self):
        self.assertEqual(zero_one_bfs([[(1, 1), (2, 0)], [], [(1, 0)], []], 0), [0, 0, 0, -1])
        self.assertEqual(dijkstra([[(1, 8), (2, 2)], [], [(1, 3)], []], 0), [0, 5, 2, None])
        self.assertEqual(dijkstra_dense([[(1, 8), (2, 2)], [], [(1, 3)], []], 0), [0, 5, 2, None])
        with self.assertRaises(ValueError):
            dijkstra([[(0, -1)]], 0)
        with self.assertRaises(ValueError):
            zero_one_bfs([[(0, 2)]], 0)

        edges = [(0, 1, 2), (1, 2, 0), (2, 1, -1), (2, 3, 4), (4, 4, -2), (0, 5, 7)]
        result = bellman_ford(6, edges, 0)
        self.assertEqual(result.distance, [0, None, None, None, None, 7])
        self.assertEqual(result.negative_infinite, [False, True, True, True, False, False])
        all_pairs = floyd_warshall(6, edges)
        self.assertEqual(all_pairs.distance[0], result.distance)
        self.assertEqual(all_pairs.negative_infinite[0], result.negative_infinite)
        self.assertTrue(all_pairs.negative_infinite[4][4])

        randomizer = random.Random(55)
        for _ in range(70):
            n = randomizer.randrange(1, 7)
            edges = [(randomizer.randrange(n), randomizer.randrange(n), randomizer.randrange(-4, 7))
                     for _ in range(randomizer.randrange(14))]
            all_pairs = floyd_warshall(n, edges)
            for source in range(n):
                row = bellman_ford(n, edges, source)
                self.assertEqual(row.distance, all_pairs.distance[source])
                self.assertEqual(row.negative_infinite, all_pairs.negative_infinite[source])
            graph = [[] for _ in range(n)]
            for a, b, weight in edges:
                graph[a].append((b, abs(weight)))
            self.assertEqual(dijkstra_dense(graph, 0), dijkstra(graph, 0))

    def test_lca(self):
        tree = LowestCommonAncestor(7, [(0, 1), (0, 2), (1, 3), (1, 4), (2, 5), (5, 6)])
        self.assertEqual(tree.lca(3, 4), 1)
        self.assertEqual(tree.lca(4, 6), 0)
        self.assertEqual(tree.distance(4, 6), 5)
        self.assertEqual(tree.kth_ancestor(6, 2), 2)
        self.assertIsNone(tree.kth_ancestor(6, 4))
        self.assertEqual(LowestCommonAncestor(1, []).lca(0, 0), 0)
        with self.assertRaises(ValueError):
            LowestCommonAncestor(3, [(0, 1), (0, 1)])

    def test_flow_against_all_cuts(self):
        randomizer = random.Random(56)
        for _ in range(90):
            n = randomizer.randrange(2, 7)
            edges = [(randomizer.randrange(n), randomizer.randrange(n), randomizer.randrange(7))
                     for _ in range(randomizer.randrange(18))]
            network = Dinic(n)
            recursive = Dinic(n)
            for edge in edges:
                network.add_edge(*edge)
                recursive.add_edge(*edge)

            def capacity(in_source_side):
                return sum(w for a, b, w in edges if in_source_side[a] and not in_source_side[b])

            expected = min(capacity((True, *middle, False))
                           for middle in itertools.product((False, True), repeat=n - 2))
            first = network.max_flow(0, n - 1, 2)
            self.assertEqual(first, min(2, expected))
            self.assertEqual(recursive.max_flow_recursive(0, n - 1, 2), first)
            self.assertEqual(first + network.max_flow(0, n - 1), expected)
            self.assertEqual(first + recursive.max_flow_recursive(0, n - 1), expected)
            self.assertEqual(network.max_flow(0, n - 1), 0)
            self.assertEqual(recursive.max_flow(0, n - 1), 0)
            self.assertEqual(capacity(network.min_cut_reachable(0)), expected)
            self.assertEqual(capacity(recursive.min_cut_reachable(0)), expected)

    def test_matching_against_exhaustive_search(self):
        randomizer = random.Random(57)
        for _ in range(100):
            right_count = randomizer.randrange(6)
            graph = [[right for right in range(right_count) if randomizer.randrange(2)]
                     for _ in range(randomizer.randrange(6))]

            def best(left, used):
                if left == len(graph):
                    return 0
                choices = [best(left + 1, used)]
                for right in graph[left]:
                    if right not in used:
                        choices.append(1 + best(left + 1, used | {right}))
                return max(choices)

            expected = best(0, set())
            for match in (maximum_bipartite_matching, maximum_bipartite_matching_recursive):
                result = match(graph, right_count)
                pairs = [(left, right) for left, right in enumerate(result.left_to_right) if right != -1]
                self.assertEqual(len(pairs), expected)
                for left, right in pairs:
                    self.assertIn(right, graph[left])
                    self.assertEqual(result.right_to_left[right], left)

    def test_iterative_algorithms_handle_deep_paths(self):
        n = 1400
        graph = [[i + 1] for i in range(n - 1)] + [[]]
        self.assertEqual(len(dfs_iterative(graph, 0)), n)
        self.assertEqual(len(strongly_connected_components(graph)), n)
        self.assertEqual(len(bridges_and_cut_vertices(n, [(i, i + 1) for i in range(n - 1)]).bridge_ids), n - 1)
        network = Dinic(n)
        for i in range(n - 1):
            network.add_edge(i, i + 1, 2)
        self.assertEqual(network.max_flow(0, n - 1), 2)

    def test_prim_and_second_tree_against_enumeration(self):
        randomizer = random.Random(75)
        for _ in range(80):
            n = randomizer.randrange(1, 6)
            edges = [(randomizer.randrange(n), randomizer.randrange(n), randomizer.randrange(-2, 4))
                     for _ in range(randomizer.randrange(9))]
            kruskal = kruskal_forest(n, edges)
            prim = prim_forest(n, edges)
            self.assertEqual((prim.total_weight, prim.components),
                             (kruskal.total_weight, kruskal.components))
            candidates = []
            for subset in itertools.combinations(range(len(edges)), n - 1):
                graph = [[] for _ in range(n)]
                weight = 0
                for edge in subset:
                    a, b, cost = edges[edge]
                    graph[a].append(b)
                    graph[b].append(a)
                    weight += cost
                if len(connected_components(graph)) == 1 and set(subset) != set(kruskal.edge_ids):
                    candidates.append(weight)
            self.assertEqual(second_best_mst_weight(n, edges), min(candidates, default=None))

    def test_prufer_code(self):
        self.assertEqual(prufer_decode([]), [(0, 1)])
        randomizer = random.Random(76)
        for n in range(2, 30):
            code = [randomizer.randrange(n) for _ in range(n - 2)]
            tree = prufer_decode(code)
            self.assertEqual(len(tree), n - 1)
            self.assertEqual(prufer_encode(n, tree), code)
        with self.assertRaises(ValueError):
            prufer_encode(3, [(0, 1), (0, 1)])

    def test_extract_negative_cycle(self):
        randomizer = random.Random(77)
        self.assertIsNone(negative_cycle_edges(0, []))
        for _ in range(100):
            n = randomizer.randrange(1, 7)
            edges = [(randomizer.randrange(n), randomizer.randrange(n), randomizer.randrange(-5, 8))
                     for _ in range(randomizer.randrange(13))]
            cycle = negative_cycle_edges(n, edges)
            marks = floyd_warshall(n, edges).negative_infinite
            self.assertEqual(cycle is not None, any(marks[v][v] for v in range(n)))
            if cycle:
                self.assertLess(sum(edges[edge][2] for edge in cycle), 0)
                self.assertTrue(all(edges[a][1] == edges[b][0]
                                    for a, b in zip(cycle, cycle[1:] + cycle[:1])))

    def test_stoer_wagner_against_all_bipartitions(self):
        randomizer = random.Random(78)
        self.assertIsNone(stoer_wagner_min_cut(1, [(0, 0, 8)]))
        for _ in range(80):
            n = randomizer.randrange(2, 7)
            edges = [(randomizer.randrange(n), randomizer.randrange(n), randomizer.randrange(8))
                     for _ in range(randomizer.randrange(14))]

            def cut(side):
                return sum(weight for a, b, weight in edges if (a in side) != (b in side))

            expected = min(cut({v for v in range(n) if mask & (1 << v)})
                           for mask in range(1, (1 << n) - 1))
            found = stoer_wagner_min_cut(n, edges)
            self.assertEqual(found.weight, expected)
            self.assertTrue(0 < len(set(found.side)) < n)
            self.assertEqual(cut(set(found.side)), expected)

    def test_minimum_cost_flow_against_enumeration(self):
        randomizer = random.Random(79)
        for _ in range(70):
            n, limit = 4, randomizer.randrange(5)
            edges = [(a, b, randomizer.randrange(3), randomizer.randrange(-3, 6))
                     for a in range(n) for b in range(a + 1, n)]
            expected = (0, 0)
            for amounts in itertools.product(*(range(capacity + 1) for _, _, capacity, _ in edges)):
                net = [0] * n
                cost = 0
                for amount, (a, b, _, unit) in zip(amounts, edges):
                    net[a] += amount
                    net[b] -= amount
                    cost += amount * unit
                if 0 <= net[0] <= limit and net[1:-1] == [0, 0] and net[-1] == -net[0]:
                    expected = min(expected, (-net[0], cost))
            result = minimum_cost_flow(n, edges, 0, n - 1, limit)
            self.assertEqual((-result.flow, result.cost), expected)

    def test_hungarian_against_permutations(self):
        randomizer = random.Random(80)
        self.assertEqual(hungarian_assignment([]), (0, []))
        with self.assertRaises(ValueError):
            hungarian_assignment([[1], [2]])
        for _ in range(80):
            rows = randomizer.randrange(1, 5)
            columns = randomizer.randrange(rows, 7)
            costs = [[randomizer.randrange(-8, 9) for _ in range(columns)] for _ in range(rows)]
            result = hungarian_assignment(costs)
            expected = min(sum(costs[i][column] for i, column in enumerate(order))
                           for order in itertools.permutations(range(columns), rows))
            self.assertEqual(result.cost, expected)
            self.assertEqual(len(set(result.column_for_row)), rows)
            self.assertEqual(sum(costs[i][column] for i, column in enumerate(result.column_for_row)), expected)

    def test_euler_tour_lca_against_binary_lifting(self):
        randomizer = random.Random(91)
        for n in range(1, 35):
            edges = [(vertex, randomizer.randrange(vertex)) for vertex in range(1, n)]
            root = randomizer.randrange(n)
            euler = EulerTourLca(n, edges, root)
            lifting = LowestCommonAncestor(n, edges, root)
            for a in range(n):
                for b in range(n):
                    self.assertEqual(euler.lca(a, b), lifting.lca(a, b))

    def test_pape_against_bellman_ford(self):
        randomizer = random.Random(92)
        for n in range(2, 14):
            graph = [[] for _ in range(n)]
            edges = []
            for a in range(n):
                for b in range(a + 1, n):
                    if randomizer.randrange(3) == 0:
                        weight = randomizer.randrange(-5, 7)
                        edges.append((a, b, weight))
                        graph[a].append((b, weight))
            for source in range(n):
                self.assertEqual(desopo_pape(graph, source), bellman_ford(n, edges, source).distance)
        with self.assertRaises(ValueError):
            desopo_pape([[(1, 0)], [(0, -1)]], 0)
        self.assertEqual(desopo_pape([[], [(1, -1)]], 0), [0, None])

    def test_flow_with_demands_against_enumeration(self):
        randomizer = random.Random(93)
        for _ in range(85):
            n = randomizer.randrange(2, 5)
            edges = []
            for _ in range(randomizer.randrange(7)):
                lower = randomizer.randrange(2)
                edges.append((randomizer.randrange(n), randomizer.randrange(n),
                              lower, lower + randomizer.randrange(3)))
            for terminals in (None, (0, n - 1)):
                def valid(values):
                    net = [0] * n
                    for amount, (a, b, lower, upper) in zip(values, edges):
                        if not lower <= amount <= upper:
                            return False
                        net[a] += amount
                        net[b] -= amount
                    if terminals is None:
                        return not any(net)
                    return net[0] >= 0 and net[0] == -net[-1] and not any(net[1:-1])

                expected = any(valid(values) for values in itertools.product(
                    *(range(lower, upper + 1) for _, _, lower, upper in edges)))
                found = flow_with_demands(n, edges, terminals)
                self.assertEqual(found is not None, expected)
                if found is not None:
                    self.assertEqual(len(found), len(edges))
                    self.assertTrue(valid(found))

    def test_kirchhoff_against_tree_enumeration(self):
        self.assertEqual(count_spanning_trees(0, []), 0)
        self.assertEqual(count_spanning_trees(1, [(0, 0)]), 1)
        self.assertEqual(count_spanning_trees(4, list(itertools.combinations(range(4), 2))), 16)
        randomizer = random.Random(94)
        for _ in range(80):
            n = randomizer.randrange(1, 6)
            edges = [(randomizer.randrange(n), randomizer.randrange(n))
                     for _ in range(randomizer.randrange(9))]
            expected = 0
            for subset in itertools.combinations(edges, n - 1):
                graph = [[] for _ in range(n)]
                for a, b in subset:
                    graph[a].append(b)
                    graph[b].append(a)
                expected += len(connected_components(graph)) == 1
            self.assertEqual(count_spanning_trees(n, edges), expected)


if __name__ == "__main__":
    unittest.main()
