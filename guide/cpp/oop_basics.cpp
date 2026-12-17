#include <iostream>
#include <stdexcept>

class Stock {
public:
    explicit Stock(int units) : units_(units) {
        if (units < 0) throw std::invalid_argument("negative stock");
    }

    int units() const { return units_; }

    bool take(int requested) {
        if (requested < 0) throw std::invalid_argument("negative request");
        if (requested > units_) return false;
        units_ -= requested;
        return true;
    }

private:
    int units_;
};

int main() {
    Stock original{8};
    Stock snapshot = original;
    Stock& shared = original;

    shared.take(3);
    snapshot.take(1);
    const bool accepted = original.take(6);

    std::cout << "original=" << original.units() << '\n'
              << "snapshot=" << snapshot.units() << '\n'
              << "large request=" << (accepted ? "accepted" : "declined") << '\n';
}
