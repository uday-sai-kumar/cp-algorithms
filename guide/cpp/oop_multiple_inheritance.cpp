#include <iostream>
#include <string>
#include <utility>

struct Common {
    explicit Common(std::string start) : text(std::move(start)) {}
    std::string text;
};

struct Checked : virtual Common {
    Checked() : Common("checked") {}
    void check() { text += "+check"; }
};

struct Logged : virtual Common {
    Logged() : Common("logged") {}
    void log() { text += "+log"; }
};

struct Job : Checked, Logged {
    Job() : Common("job") {
        check();
        log();
    }
};

int main() {
    const Job job;
    std::cout << job.text << '\n';
}
