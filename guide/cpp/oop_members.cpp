#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

class Ticket {
public:
    Ticket(std::string label, int price)
        : label_(std::move(label)), price_(price) {
        if (label_.empty() || price_ < 0) {
            throw std::invalid_argument("invalid ticket");
        }
    }

    static Ticket standard(std::string label) {
        return Ticket(std::move(label), 18);
    }

    static constexpr std::string_view currency = "USD";

    void apply_discount(int amount) {
        if (amount < 0 || amount > price_) {
            throw std::invalid_argument("invalid discount");
        }
        price_ -= amount;
    }

    int price() const { return price_; }
    const std::string& label() const { return label_; }

private:
    std::string label_;
    int price_;
};

int main() {
    auto local = Ticket::standard("Local");
    const Ticket express{"Express", 24};
    local.apply_discount(3);
    std::cout << local.label() << ' ' << Ticket::currency << ' ' << local.price() << '\n'
              << express.label() << ' ' << Ticket::currency << ' ' << express.price() << '\n';
}
