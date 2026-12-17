#include <iostream>
#include <string>
#include <utility>

class Notice {
public:
    explicit Notice(std::string text) : text_(std::move(text)) {}
    virtual ~Notice() = default;

    virtual std::string render() const { return text_; }

private:
    std::string text_;
};

class UrgentNotice final : public Notice {
public:
    explicit UrgentNotice(std::string text) : Notice(std::move(text)) {}

    std::string render() const override {
        return "URGENT " + Notice::render();
    }
};

void print_notice(const Notice& notice) {
    std::cout << notice.render() << '\n';
}

int main() {
    const Notice ordinary{"Door open"};
    const UrgentNotice urgent{"Door open"};
    print_notice(ordinary);
    print_notice(urgent);
}
