#include <iostream>
#include <stdexcept>

class Session {
public:
    Session() { std::cout << "enter\n"; }
    ~Session() { std::cout << "exit\n"; }
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;
};

int divide(int numerator, int denominator) {
    if (denominator == 0) throw std::invalid_argument("zero denominator");
    if (numerator < 0 || denominator < 0) {
        throw std::invalid_argument("expected nonnegative inputs");
    }
    return numerator / denominator;
}

int main() {
    try {
        const Session session;
        divide(12, 0);
    } catch (const std::invalid_argument& error) {
        std::cout << "caught " << error.what() << '\n';
    }
    std::cout << "continue\n";
}
