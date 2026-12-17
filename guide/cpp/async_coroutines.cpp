#include <coroutine>
#include <exception>
#include <iostream>
#include <utility>

class Ticks {
public:
    struct promise_type;
    using Handle = std::coroutine_handle<promise_type>;

    struct promise_type {
        int current = 0;
        std::exception_ptr failure;

        Ticks get_return_object() { return Ticks(Handle::from_promise(*this)); }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int value) noexcept {
            current = value;
            return {};
        }
        void return_void() noexcept {}
        void unhandled_exception() noexcept { failure = std::current_exception(); }
    };

    Ticks(const Ticks&) = delete;
    Ticks& operator=(const Ticks&) = delete;
    Ticks(Ticks&& other) noexcept : handle_(std::exchange(other.handle_, {})) {}
    ~Ticks() {
        if (handle_) {
            handle_.destroy();
        }
    }

    bool advance() {
        if (!handle_ || handle_.done()) {
            return false;
        }
        handle_.resume();
        if (handle_.promise().failure) {
            std::rethrow_exception(handle_.promise().failure);
        }
        return !handle_.done();
    }

    // Call after advance() returns true.
    int current() const { return handle_.promise().current; }

private:
    explicit Ticks(Handle handle) : handle_(handle) {}
    Handle handle_;
};

Ticks ticks() {
    for (int i = 1; i <= 3; ++i) {
        co_yield i;
    }
}

int main() {
    auto source = ticks();
    while (source.advance()) {
        std::cout << "tick=" << source.current() << '\n';
    }
}
