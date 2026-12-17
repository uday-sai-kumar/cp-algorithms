#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <random>
#include <stdexcept>
#include <utility>

namespace cp {

class TreapSet {
    struct Node {
        Node(std::int64_t value, std::uint64_t rank) : key(value), priority(rank) {}

        std::int64_t key;
        std::uint64_t priority;
        std::size_t size = 1;
        std::unique_ptr<Node> left, right;
    };

public:
    explicit TreapSet(std::uint64_t seed = 1) : random_(seed) {}

    std::size_t size() const { return size_of(root_); }

    bool contains(std::int64_t key) const {
        auto* node = root_.get();
        while (node && node->key != key) {
            node = key < node->key ? node->left.get() : node->right.get();
        }
        return node != nullptr;
    }

    bool insert(std::int64_t key) { return insert_at(root_, key); }

    bool erase(std::int64_t key) { return erase_at(root_, key); }

    // docs:begin select-by-rank-iterative
    std::int64_t kth(std::size_t rank) const {
        if (rank >= size()) throw std::out_of_range("invalid rank");
        auto* node = root_.get();
        while (node) {
            const auto smaller = size_of(node->left);
            if (rank == smaller) return node->key;
            if (rank < smaller) {
                node = node->left.get();
            } else {
                rank -= smaller + 1;
                node = node->right.get();
            }
        }
        throw std::logic_error("inconsistent treap size");
    }
    // docs:end select-by-rank-iterative

    // docs:begin select-by-rank-recursive
    std::int64_t kth_recursive(std::size_t rank) const {
        if (rank >= size()) throw std::out_of_range("invalid rank");
        const auto select = [](auto&& visit, const Node* node, std::size_t rank) -> std::int64_t {
            if (!node) throw std::logic_error("inconsistent treap size");
            const auto smaller = size_of(node->left);
            if (rank == smaller) return node->key;
            if (rank < smaller) return visit(visit, node->left.get(), rank);
            return visit(visit, node->right.get(), rank - smaller - 1);
        };
        return select(select, root_.get(), rank);
    }
    // docs:end select-by-rank-recursive

private:
    using Child = std::unique_ptr<Node>;

    static std::size_t size_of(const Child& node) { return node ? node->size : 0; }

    static void refresh(Node& node) {
        node.size = 1 + size_of(node.left) + size_of(node.right);
    }

    static void rotate(Child& node, bool promote_left) {
        auto child = std::move(promote_left ? node->left : node->right);
        auto& inner = promote_left ? child->right : child->left;
        (promote_left ? node->left : node->right) = std::move(inner);
        refresh(*node);
        inner = std::move(node);
        node = std::move(child);
        refresh(*node);
    }

    bool insert_at(Child& node, std::int64_t key) {
        if (!node) {
            node = std::make_unique<Node>(key, random_());
            return true;
        }
        if (node->key == key) return false;
        const bool left = key < node->key;
        auto& child = left ? node->left : node->right;
        if (!insert_at(child, key)) return false;
        if (child->priority > node->priority) rotate(node, left);
        else refresh(*node);
        return true;
    }

    static Child join(Child left, Child right) {
        if (!left) return right;
        if (!right) return left;
        if (left->priority > right->priority) {
            left->right = join(std::move(left->right), std::move(right));
            refresh(*left);
            return left;
        }
        right->left = join(std::move(left), std::move(right->left));
        refresh(*right);
        return right;
    }

    static bool erase_at(Child& node, std::int64_t key) {
        if (!node) return false;
        if (node->key == key) {
            node = join(std::move(node->left), std::move(node->right));
            return true;
        }
        auto& child = key < node->key ? node->left : node->right;
        if (!erase_at(child, key)) return false;
        refresh(*node);
        return true;
    }

    Child root_;
    std::mt19937_64 random_;
};

}  // namespace cp
