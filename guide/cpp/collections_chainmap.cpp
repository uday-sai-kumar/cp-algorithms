#include <functional>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>

using Mapping = std::unordered_map<std::string, std::string>;

std::string lookup(std::initializer_list<std::reference_wrapper<const Mapping>> layers,
                   const std::string& key) {
    for (const Mapping& layer : layers) {
        if (auto it = layer.find(key); it != layer.end()) return it->second;
    }
    throw std::out_of_range("unknown setting");
}

int main() {
    const Mapping defaults{{"theme", "light"}};
    Mapping overrides;
    const Mapping child{{"theme", "night"}};
    std::cout << "inherited=" << lookup({overrides, defaults}, "theme") << '\n';
    overrides["theme"] = "dark";
    std::cout << "overridden=" << lookup({overrides, defaults}, "theme") << '\n';
    std::cout << "scoped=" << lookup({child, overrides, defaults}, "theme") << '\n';
    std::cout << "parent=" << lookup({overrides, defaults}, "theme") << '\n';
    overrides.erase("theme");
    std::cout << "fallback=" << lookup({overrides, defaults}, "theme") << '\n';
}
