#include "graph/directed.hpp"
#include "graph/flow.hpp"
#include "graph/global_min_cut.hpp"
#include "graph/kirchhoff.hpp"
#include "graph/lowlink.hpp"
#include "graph/matching.hpp"
#include "graph/optimization.hpp"
#include "graph/paths.hpp"
#include "graph/prufer.hpp"
#include "graph/shortest_paths.hpp"
#include "graph/spanning.hpp"
#include "graph/traversal.hpp"
#include "graph/tree.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <utility>
#include <vector>

namespace {

void test_traversal_and_directed() {
    std::vector<std::vector<int>> graph{{1, 2}, {3}, {3}, {}, {}};
    assert((cp::bfs(graph, 0) == std::vector{0, 1, 1, 2, -1}));
    assert(cp::bfs_recursive(graph, 0) == cp::bfs(graph, 0));
    assert((cp::bfs_recursive({{0, 1, 1}, {0}}, 0) == std::vector{0, 1}));
    assert((cp::bipartite_coloring({{1}, {0}, {}}) == std::vector{0, 1, 0}));
    assert(cp::bipartite_coloring_recursive({{1}, {0}, {}}) ==
           cp::bipartite_coloring({{1}, {0}, {}}));
    assert(!cp::bipartite_coloring({{0}}));
    assert(!cp::bipartite_coloring_recursive({{0}}));
    assert((cp::dfs_iterative(graph, 0) == std::vector{0, 1, 3, 2}));
    assert(cp::dfs_iterative(graph, 0) == cp::dfs_recursive(graph, 0));
    assert(cp::connected_components({{1}, {0}, {}}) ==
           (std::vector<std::vector<int>>{{0, 1}, {2}}));
    assert(cp::connected_components_recursive({{1}, {0}, {}}) ==
           cp::connected_components({{1}, {0}, {}}));

    for (auto sort : {cp::topological_order, cp::topological_order_recursive}) {
        auto order = sort(graph);
        assert(order && order->size() == graph.size());
        std::vector<int> position(graph.size());
        for (int i = 0; i < static_cast<int>(order->size()); ++i) {
            position[(*order)[i]] = i;
        }
        for (int u = 0; u < static_cast<int>(graph.size()); ++u) {
            for (int v : graph[u]) assert(position[u] < position[v]);
        }
        assert(!sort({{1}, {0}}));
        assert(sort({})->empty());
    }
    assert((cp::find_directed_cycle({{}, {2}, {3}, {1}}) == std::vector{1, 2, 3, 1}));
    assert(cp::find_directed_cycle_recursive({{}, {2}, {3}, {1}}) ==
           cp::find_directed_cycle({{}, {2}, {3}, {1}}));
    assert(!cp::find_directed_cycle(graph));
    assert(!cp::find_directed_cycle_recursive(graph));
    for (auto components : {cp::strongly_connected_components,
                            cp::strongly_connected_components_recursive}) {
        auto groups = components({{1}, {0, 2}, {3}, {2, 4}, {}});
        for (auto& group : groups) std::sort(group.begin(), group.end());
        assert(groups == (std::vector<std::vector<int>>{{0, 1}, {2, 3}, {4}}));
    }

    cp::TwoSat formula(2);
    formula.add_clause(0, true, 0, true);
    formula.add_clause(0, false, 1, false);
    assert(formula.solve() == (std::vector<bool>{true, false}));
    formula.add_clause(1, true, 1, true);
    assert(!formula.solve());
    assert(cp::TwoSat(0).solve()->empty());
}

void test_undirected() {
    std::vector<std::pair<int, int>> edges{{0, 1}, {0, 1}, {1, 1}, {1, 2}};
    auto lowlink = cp::bridges_and_cut_vertices(4, edges);
    assert(lowlink.bridge_ids == std::vector{3});
    assert(lowlink.cut_vertices == std::vector{1});
    auto recursive = cp::bridges_and_cut_vertices_recursive(4, edges);
    assert(recursive.bridge_ids == lowlink.bridge_ids);
    assert(recursive.cut_vertices == lowlink.cut_vertices);
    assert(!cp::strong_orientation(4, edges));
    assert(!cp::strong_orientation_recursive(4, edges));
    auto oriented = cp::strong_orientation(3, {{0, 1}, {0, 1}, {1, 2}, {2, 0}, {2, 2}});
    assert(oriented == cp::strong_orientation_recursive(3, {{0, 1}, {0, 1}, {1, 2}, {2, 0}, {2, 2}}));
    assert(oriented && oriented->size() == 5);
    std::vector<std::vector<int>> directed(3);
    for (auto [a, b] : *oriented) directed[a].push_back(b);
    assert(cp::strongly_connected_components(directed).size() == 1);
    auto trail = cp::undirected_euler_trail(4, edges);
    assert(trail == cp::undirected_euler_trail_recursive(4, edges));
    assert(trail && trail->size() == edges.size() + 1);
    std::map<std::pair<int, int>, int> remaining;
    for (auto [a, b] : edges) ++remaining[std::minmax(a, b)];
    for (std::size_t i = 1; i < trail->size(); ++i) {
        assert(--remaining[std::minmax((*trail)[i - 1], (*trail)[i])] >= 0);
    }
    assert(!cp::undirected_euler_trail(4, {{0, 0}, {1, 1}}));
    assert(!cp::undirected_euler_trail_recursive(4, {{0, 0}, {1, 1}}));
    assert(!cp::undirected_euler_trail(4, {{0, 1}, {0, 2}, {0, 3}}));
    assert(cp::undirected_euler_trail(0, {})->empty());
    assert(cp::undirected_euler_trail_recursive(0, {})->empty());
    assert(cp::undirected_euler_trail(1, {}) == std::vector{0});

    auto forest = cp::kruskal_forest(
        5, {{0, 1, 5}, {1, 2, 1}, {0, 2, 2}, {3, 4, -4}, {3, 3, -9}});
    assert(forest.total_weight == -1 && forest.components == 2);
    assert((forest.edge_ids == std::vector{3, 1, 2}));
}

void test_shortest_paths() {
    assert(cp::zero_one_bfs({{{1, 1}, {2, 0}}, {}, {{1, 0}}, {}}, 0) ==
           (std::vector{0, 0, 0, -1}));
    using Distance = std::optional<long long>;
    assert(cp::dijkstra({{{1, 8}, {2, 2}}, {}, {{1, 3}}, {}}, 0) ==
           (std::vector<Distance>{0, 5, 2, std::nullopt}));
    assert(cp::dijkstra_dense({{{1, 8}, {2, 2}}, {}, {{1, 3}}, {}}, 0) ==
           (std::vector<Distance>{0, 5, 2, std::nullopt}));
    auto maximum = std::numeric_limits<long long>::max();
    assert(cp::dijkstra({{{1, maximum}}, {}}, 0)[1] == maximum);
    try {
        static_cast<void>(cp::dijkstra({{{1, maximum}}, {{0, 1}}}, 0));
        assert(false);
    } catch (const std::overflow_error&) {
    }

    std::vector<cp::WeightedEdge> edges{
        {0, 1, 2}, {1, 2, 0}, {2, 1, -1}, {2, 3, 4}, {4, 4, -2}, {0, 5, 7}};
    auto single = cp::bellman_ford(6, edges, 0);
    assert(single.distance ==
           (std::vector<Distance>{0, std::nullopt, std::nullopt, std::nullopt, std::nullopt, 7}));
    assert(single.negative_infinite == (std::vector<bool>{false, true, true, true, false, false}));
    auto multi = cp::floyd_warshall(6, edges);
    assert(multi.distance[0] == single.distance);
    assert(multi.negative_infinite[0] == single.negative_infinite);
    assert(multi.negative_infinite[4][4]);
}

void test_tree_and_matching() {
    cp::LowestCommonAncestor tree(7, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {5, 6}});
    assert(tree.lca(3, 4) == 1);
    assert(tree.lca(4, 6) == 0);
    assert(tree.distance(4, 6) == 5);
    assert(tree.kth_ancestor(6, 2) == 2);
    assert(!tree.kth_ancestor(6, 4));
    assert(cp::LowestCommonAncestor(1, {}).lca(0, 0) == 0);

    auto matching = cp::maximum_bipartite_matching({{0, 1}, {0}, {1, 2}, {}}, 3);
    assert((matching.left_to_right == std::vector{1, 0, 2, -1}));
    assert((matching.right_to_left == std::vector{1, 0, 2}));
    auto recursive = cp::maximum_bipartite_matching_recursive({{0, 1}, {0}, {1, 2}, {}}, 3);
    assert(recursive.left_to_right == matching.left_to_right);
    assert(recursive.right_to_left == matching.right_to_left);
}

void test_flow_against_all_cuts() {
    std::mt19937 random{64};
    for (int trial = 0; trial < 100; ++trial) {
        int n = 2 + static_cast<int>(random() % 5);
        cp::Dinic flow(n);
        cp::Dinic recursive(n);
        std::vector<cp::WeightedEdge> edges;
        for (int edge = 0; edge < 14; ++edge) {
            int a = static_cast<int>(random() % n);
            int b = static_cast<int>(random() % n);
            long long capacity = random() % 7;
            edges.emplace_back(a, b, capacity);
            flow.add_edge(a, b, capacity);
            recursive.add_edge(a, b, capacity);
        }
        long long expected = std::numeric_limits<long long>::max();
        for (int mask = 1; mask < (1 << (n - 1)); mask += 2) {
            long long capacity = 0;
            for (auto [a, b, weight] : edges) {
                if ((mask & (1 << a)) && !(mask & (1 << b))) capacity += weight;
            }
            expected = std::min(expected, capacity);
        }
        long long initial = flow.max_flow(0, n - 1, 2);
        assert(initial == std::min(2LL, expected));
        assert(recursive.max_flow_recursive(0, n - 1, 2) == initial);
        assert(initial + flow.max_flow(0, n - 1) == expected);
        assert(initial + recursive.max_flow_recursive(0, n - 1) == expected);
        assert(flow.max_flow(0, n - 1) == 0);
        assert(recursive.max_flow(0, n - 1) == 0);
        auto reachable = flow.min_cut_reachable(0);
        long long cut_capacity = 0;
        for (auto [a, b, weight] : edges) {
            if (reachable[a] && !reachable[b]) cut_capacity += weight;
        }
        assert(cut_capacity == expected);
    }
}

void test_graph_extensions() {
    std::vector<cp::WeightedEdge> edges{{0, 1, 1}, {1, 2, 1}, {0, 2, 1}, {2, 2, -4}};
    assert(cp::prim_forest(3, edges).total_weight == 2);
    assert(cp::second_best_mst_weight(3, edges) == 2);
    assert(cp::second_best_mst_weight(3, {{0, 1, 1}, {1, 2, 2}, {0, 2, 3}}) == 4);
    assert(!cp::second_best_mst_weight(3, {{0, 1, 1}, {1, 2, 2}}));

    std::vector code{4, 0, 0};
    assert(cp::prufer_encode(5, cp::prufer_decode(code)) == code);
    assert(cp::prufer_encode(2, cp::prufer_decode({})).empty());
    assert(cp::negative_cycle_edges(3, {{0, 1, -2}, {1, 0, 1}, {2, 2, -3}})
               == std::vector{2});
    assert(!cp::negative_cycle_edges(3, {{0, 1, -2}, {1, 0, 2}}));

    auto cut = cp::stoer_wagner_min_cut(3, {{0, 1, 2}, {0, 2, 5}, {1, 2, 3}, {2, 2, 10}});
    assert(cut && cut->weight == 5);
    assert(cp::stoer_wagner_min_cut(3, {{0, 1, 2}})->weight == 0);
    assert(!cp::stoer_wagner_min_cut(1, {}));

    auto flow = cp::minimum_cost_flow(6, {
        {0, 1, 1, 0}, {0, 2, 1, 0},
        {1, 3, 1, 1}, {1, 4, 1, 2}, {2, 3, 1, 1}, {2, 4, 1, 100},
        {3, 5, 1, 0}, {4, 5, 1, 0}}, 0, 5, 3);
    assert(flow.flow == 2 && flow.cost == 3);
    auto assignment = cp::hungarian_assignment({{-2, 0, 3}, {0, -1, 2}});
    assert(assignment.cost == -3 && assignment.column_for_row == std::vector({0, 1}));
}

void test_final_graph_topics() {
    cp::EulerTourLca lca(5, {{0, 1}, {1, 2}, {1, 3}, {3, 4}}, 2);
    assert(lca.lca(0, 4) == 1 && lca.lca(0, 2) == 2);
    assert(lca.lca(4, 3) == 3 && lca.lca(4, 4) == 4);

    auto ordered = cp::desopo_pape({{{1, 2}, {2, 4}}, {}, {{1, -5}}, {}}, 0);
    assert((ordered == std::vector<std::optional<long long>>{0, -1, 4, std::nullopt}));
    try {
        static_cast<void>(cp::desopo_pape({{{1, 0}}, {{0, -1}}}, 0));
        assert(false);
    } catch (const std::invalid_argument&) {
    }

    assert(!cp::flow_with_demands(2, {{0, 1, 2, 3}}));
    assert(cp::flow_with_demands(2, {{0, 1, 2, 3}}, std::pair{0, 1})
               == std::vector{2LL});
    assert((cp::flow_with_demands(2, {{0, 1, 2, 3}, {1, 0, 0, 3}})
               == std::vector{2LL, 2LL}));
    assert(cp::count_spanning_trees(4, {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}}) == 16);
    assert(cp::count_spanning_trees(2, {{0, 1}, {0, 1}, {0, 0}}) == 2);
    assert(cp::count_spanning_trees(3, {{0, 1}}) == 0);
}

}  // namespace

int main() {
    test_traversal_and_directed();
    test_undirected();
    test_shortest_paths();
    test_tree_and_matching();
    test_flow_against_all_cuts();
    test_graph_extensions();
    test_final_graph_topics();
    std::cout << "C++ graph tests passed\n";
}
