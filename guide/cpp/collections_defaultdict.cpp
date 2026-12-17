#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::unordered_map<std::string, std::vector<int>> bins;
    std::cout << "before=" << (bins.contains("north") ? "present" : "absent") << '\n';
    bins["east"].push_back(5);
    bins["west"].push_back(3);
    bins["east"].push_back(7);
    std::cout << "east=" << bins.at("east")[0] << ',' << bins.at("east")[1] << '\n';
    std::cout << "west=" << bins.at("west").front() << '\n';
    std::cout << "created=" << bins["north"].size() << '\n';
    std::cout << "keys=" << bins.size() << '\n';
}
