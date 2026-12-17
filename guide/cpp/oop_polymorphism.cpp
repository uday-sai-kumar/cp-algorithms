#include <cstdint>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

class Rate {
public:
    virtual ~Rate() = default;
    virtual std::uint64_t charge(std::uint32_t units) const = 0;
};

class PerUnit final : public Rate {
public:
    std::uint64_t charge(std::uint32_t units) const override {
        return std::uint64_t{4} * units;
    }
};

class Flat final : public Rate {
public:
    std::uint64_t charge(std::uint32_t) const override { return 12; }
};

class Checkout {
public:
    explicit Checkout(std::unique_ptr<const Rate> rate) : rate_(std::move(rate)) {
        if (!rate_) throw std::invalid_argument("checkout needs a rate");
    }

    std::uint64_t quote(std::uint32_t units) const { return rate_->charge(units); }

private:
    std::unique_ptr<const Rate> rate_;
};

int main() {
    Checkout per_unit{std::make_unique<PerUnit>()};
    Checkout flat{std::make_unique<Flat>()};
    std::cout << "per-unit quote=" << per_unit.quote(5) << '\n'
              << "flat quote=" << flat.quote(5) << '\n';
}
