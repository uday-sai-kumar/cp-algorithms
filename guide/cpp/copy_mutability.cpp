#include <iostream>
#include <vector>

int main() {
    std::vector<std::vector<int>> grid{{1, 2}, {3, 4}};
    auto& first_row = grid.front();
    auto independent = grid;
    first_row[1] = 9;

    std::cout << "original row " << grid[0][0] << ' ' << grid[0][1] << '\n'
              << "copy row " << independent[0][0] << ' ' << independent[0][1] << '\n'
              << "other row " << grid[1][0] << ' ' << grid[1][1] << '\n';
}
