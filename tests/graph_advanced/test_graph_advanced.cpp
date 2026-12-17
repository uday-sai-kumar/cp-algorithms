#include "graph/advanced_rmq.hpp"
#include "graph/lowlink.hpp"
#include "graph/online_bridges.hpp"
#include "graph/tree.hpp"
#include "graph/tree_structures.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

int main() {
    std::mt19937 random{112};
    for (int n = 1; n < 50; ++n) {
        std::vector<std::pair<int, int>> edges, queries;
        for (int v = 1; v < n; ++v) {
            edges.emplace_back(v, static_cast<int>(random() % v));
        }
        int root = static_cast<int>(random() % n);
        cp::LowestCommonAncestor reference(n, edges, root);
        cp::FarachColtonBenderLca linear(n, edges, root);
        for (int i = 0; i < 50; ++i) {
            queries.emplace_back(static_cast<int>(random() % n), static_cast<int>(random() % n));
        }
        auto batch = cp::tarjan_offline_lca(n, edges, queries, root);
        for (std::size_t i = 0; i < queries.size(); ++i) {
            auto [a, b] = queries[i];
            assert(batch[i] == reference.lca(a, b));
            assert(linear.lca(a, b) == batch[i]);
        }

        cp::HeavyLightDecomposition hld(n, edges, root);
        for (int v = 0; v < n; ++v) {
            auto [left, right] = hld.subtree_range(v);
            for (int i = 0; i < n; ++i) {
                bool in_range = left <= i && i < right;
                assert(in_range == (reference.lca(v, hld.vertex_at(i)) == v));
            }
        }
        for (auto [a, b] : queries) {
            std::vector<int> vertices;
            for (auto [left, right, reversed] : hld.path_segments(a, b)) {
                if (reversed) {
                    for (int i = right; i > left;) vertices.push_back(hld.vertex_at(--i));
                } else {
                    for (int i = left; i < right; ++i) vertices.push_back(hld.vertex_at(i));
                }
            }
            assert(vertices.front() == a && vertices.back() == b);
            assert(vertices.size() == static_cast<std::size_t>(reference.distance(a, b) + 1));
            for (std::size_t i = 1; i < vertices.size(); ++i) {
                assert(reference.distance(vertices[i - 1], vertices[i]) == 1);
            }
        }
        auto centroids = cp::centroid_decomposition(n, edges);
        assert(std::count(centroids.begin(), centroids.end(), -1) == 1);
    }

    for (int n : {1, 3, 16, 70, 256, 1025}) {
        std::vector<long long> values(n), walk(n);
        for (int i = 0; i < n; ++i) values[i] = random() % 11;
        for (int i = 1; i < n; ++i) walk[i] = walk[i - 1] + (random() % 2 ? 1 : -1);
        cp::LinearRangeMinimum general(values);
        cp::PlusMinusOneRmq depth(walk);
        for (int query = 0; query < 100; ++query) {
            int left = static_cast<int>(random() % n);
            int right = left + 1 + static_cast<int>(random() % (n - left));
            assert(general.minimum_index(left, right) ==
                   std::min_element(values.begin() + left, values.begin() + right) - values.begin());
            assert(depth.minimum_index(left, right) == static_cast<std::size_t>(
                   std::min_element(walk.begin() + left, walk.begin() + right) - walk.begin()));
        }
    }

    for (int n = 1; n < 28; ++n) {
        cp::OnlineBridges online(n);
        std::vector<std::pair<int, int>> edges;
        for (int trial = 0; trial < 80; ++trial) {
            int a = static_cast<int>(random() % n), b = static_cast<int>(random() % n);
            edges.emplace_back(a, b);
            int count = online.add_edge(a, b);
            assert(count == static_cast<int>(cp::bridges_and_cut_vertices(n, edges).bridge_ids.size()));
        }
    }
    std::cout << "C++ advanced graph tests passed\n";
}
