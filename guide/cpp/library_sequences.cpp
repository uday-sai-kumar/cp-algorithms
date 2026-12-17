#include <iostream>
#include <span>
#include <vector>

int main() {
    std::vector<int> owner{2, 4};
    const auto snapshot = owner;
    {
        std::span<int> view(owner);
        view.front() = 9;
    }
    owner.push_back(6);
    std::cout << "snapshot=" << snapshot.front() << '\n';
    std::cout << "owner=" << owner.front() << '\n';
    std::cout << "after_append=" << owner.size() << '\n';
}
