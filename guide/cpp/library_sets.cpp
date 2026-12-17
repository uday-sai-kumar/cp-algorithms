#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>
#include <vector>

int main() {
    const std::set a{1, 2, 4}, b{2, 4, 6};
    std::vector<int> shared;
    std::set_intersection(a.begin(), a.end(), b.begin(), b.end(),
                          std::back_inserter(shared));
    std::multiset bag{2, 2, 4};
    std::cout << "shared=" << shared.at(0) << ',' << shared.at(1) << '\n';
    std::cout << "two_count=" << bag.count(2) << '\n';
    bag.erase(bag.find(2));
    std::cout << "after_remove=" << bag.count(2) << '\n';
    std::cout << "smallest_at_least_3=" << *bag.lower_bound(3) << '\n';
}
