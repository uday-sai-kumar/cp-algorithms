#include <iostream>
#include <optional>

int choose_score(std::optional<int> score, int fallback) {
    return score.value_or(fallback);
}

int main() {
    int rounds{};
    const std::optional<int> missing;
    const std::optional<int> zero{0};
    const std::optional<int> earned{7};

    std::cout << "rounds " << rounds << '\n'
              << "missing " << choose_score(missing, 12) << '\n'
              << "zero " << choose_score(zero, 12) << '\n'
              << "earned " << choose_score(earned, 12) << '\n';
}
