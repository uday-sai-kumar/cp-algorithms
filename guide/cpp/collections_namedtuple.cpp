#include <iostream>
#include <string>

struct Result {
    std::string name;
    int score = 0;
};

int main() {
    const Result original{"oak", 8};
    const auto& [name, score] = original;
    const Result fallback{"ash"};
    auto updated = original;
    updated.score = 11;
    std::cout << "original=" << name << ',' << score << '\n';
    std::cout << "default=" << fallback.score << '\n';
    std::cout << "replaced=" << updated.name << ',' << updated.score << '\n';
    std::cout << "fields=name,score\n";
}
