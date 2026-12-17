#include <iostream>
#include <stdexcept>

class Percentage {
public:
    explicit Percentage(int value) { set(value); }

    int get() const { return value_; }

    void set(int value) {
        if (value < 0 || value > 100) {
            throw std::out_of_range("percentage");
        }
        value_ = value;
    }

private:
    int value_{};
};

struct Progress {
    Percentage downloaded;
    Percentage verified;
};

int main() {
    Progress progress{Percentage(60), Percentage(40)};
    progress.verified.set(55);
    try {
        progress.downloaded.set(120);
    } catch (const std::out_of_range&) {
        std::cout << "rejected\n";
    }
    std::cout << progress.downloaded.get() << ' ' << progress.verified.get() << '\n';
}
