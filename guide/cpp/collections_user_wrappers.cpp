#include <algorithm>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

class Scores {
public:
    void set(const std::string& name, int value) {
        if (value < 0) throw std::invalid_argument("negative score");
        values_[name] = value;
    }
    int get(const std::string& name) const { return values_.at(name); }
private:
    std::map<std::string, int> values_;
};

int main() {
    Scores scores;
    scores.set("oak", 6);
    bool rejected = false;
    try {
        scores.set("oak", -1);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    const std::vector<int> original{4, 8};
    auto wrapped = original;
    wrapped.push_back(9);
    std::string label = "oak";
    const std::string lower = "abcdefghijklmnopqrstuvwxyz", upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::transform(label.begin(), label.end(), label.begin(), [&](char c) {
        return upper.at(lower.find(c));
    });
    std::cout << "score=" << scores.get("oak") << '\n';
    std::cout << "rejected=" << (rejected ? "yes" : "no") << '\n';
    std::cout << "original_count=" << original.size() << '\n';
    std::cout << "wrapped_count=" << wrapped.size() << '\n';
    std::cout << "label=" << label << '\n';
}
