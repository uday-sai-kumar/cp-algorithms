#include <cstdio>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

struct CloseFile {
    void operator()(std::FILE* file) const noexcept { std::fclose(file); }
};

using File = std::unique_ptr<std::FILE, CloseFile>;

int main() {
    File original{std::tmpfile()};
    if (!original) throw std::runtime_error("cannot create temporary file");
    File owner = std::move(original);
    std::FILE& borrowed = *owner;
    if (std::fputs("OK", &borrowed) == EOF) {
        throw std::runtime_error("temporary file write failed");
    }
    if (std::fseek(&borrowed, 0, SEEK_SET) != 0) {
        throw std::runtime_error("temporary file seek failed");
    }
    char data[3]{};
    if (std::fread(data, 1, 2, &borrowed) != 2) {
        throw std::runtime_error("temporary file read failed");
    }
    std::cout << "read " << data << '\n';
    owner.reset();
    std::cout << "closed\n";
}
