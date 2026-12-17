#include <array>
#include <cstddef>
#include <iostream>
#include <memory_resource>
#include <span>
#include <vector>

int main() {
    alignas(int) std::array<std::byte, 128> buffer{};
    std::pmr::monotonic_buffer_resource arena(buffer.data(), buffer.size());
    std::pmr::vector<int> source({1, 2, 3}, &arena);
    const std::vector<int> snapshot(source.begin(), source.end());

    std::span<int> borrowed(source);
    borrowed[1] = 9;
    std::cout << "source=" << source[1] << "\nsnapshot=" << snapshot[1] << '\n';
}
