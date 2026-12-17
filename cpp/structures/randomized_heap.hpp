#pragma once

#include <cstdint>
#include <memory>
#include <random>
#include <stdexcept>
#include <utility>

namespace cp {

class RandomizedHeap {
    struct Node {
        explicit Node(std::int64_t value) : value(value) {}
        std::int64_t value;
        std::unique_ptr<Node> left, right;
    };

public:
    explicit RandomizedHeap(std::uint64_t seed = 1) : random_(seed) {}

    bool empty() const { return !root_; }

    std::int64_t minimum() const {
        if (empty()) throw std::out_of_range("heap is empty");
        return root_->value;
    }

    void push(std::int64_t value) {
        auto singleton = std::make_unique<Node>(value);
        root_ = join(std::move(root_), std::move(singleton));
    }

    std::int64_t pop() {
        const auto value = minimum();
        root_ = join(std::move(root_->left), std::move(root_->right));
        return value;
    }

    // Move all entries from another heap into this heap.
    void meld(RandomizedHeap& other) {
        if (&other != this) root_ = join(std::move(root_), std::move(other.root_));
    }

    void meld_iterative(RandomizedHeap& other) {
        if (&other != this) root_ = join_iterative(std::move(root_), std::move(other.root_));
    }

private:
    // docs:begin heap-join-recursive
    std::unique_ptr<Node> join(std::unique_ptr<Node> a, std::unique_ptr<Node> b) {
        if (!a) return b;
        if (!b) return a;
        if (a->value > b->value) a.swap(b);

        auto& child = (random_() & 1) ? a->left : a->right;
        child = join(std::move(child), std::move(b));
        return a;
    }
    // docs:end heap-join-recursive

    // docs:begin heap-join-iterative
    std::unique_ptr<Node> join_iterative(std::unique_ptr<Node> a, std::unique_ptr<Node> b) {
        std::unique_ptr<Node> result;
        // Track the empty child link where the next selected root belongs.
        auto* link = &result;
        while (a && b) {
            if (a->value > b->value) a.swap(b);
            *link = std::move(a);
            auto& child = (random_() & 1) ? (*link)->left : (*link)->right;
            a = std::move(child);
            link = &child;
        }
        *link = a ? std::move(a) : std::move(b);
        return result;
    }
    // docs:end heap-join-iterative

    std::unique_ptr<Node> root_;
    std::mt19937_64 random_;
};

}  // namespace cp
