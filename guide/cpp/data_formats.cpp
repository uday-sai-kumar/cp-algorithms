#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

// The first CSV field must be quoted. The second is an unquoted integer.
std::pair<std::string, int> parse_record(std::string_view row) {
    if (row.empty() || row.front() != '"') {
        throw std::invalid_argument("expected quoted name");
    }
    std::string name;
    for (std::size_t pos = 1; pos < row.size(); ++pos) {
        const char ch = row[pos];
        if (ch != '"') {
            name += ch;
            continue;
        }
        ++pos;
        if (pos < row.size() && row[pos] == '"') {
            name += '"';
            continue;
        }
        if (pos >= row.size() || row[pos] != ',') {
            break;
        }
        int score = 0;
        const char* start = row.data() + pos + 1;
        const char* end = row.data() + row.size();
        const auto [next, error] = std::from_chars(start, end, score);
        if (error != std::errc{} || next != end) {
            break;
        }
        return {name, score};
    }
    throw std::invalid_argument("invalid record");
}

int main() {
    for (std::string_view row : {R"("Ada, A.",7)", R"("Grace",5)"}) {
        const auto [name, score] = parse_record(row);
        std::cout << name << ':' << score << '\n';
    }
}
