#include <algorithm>
#include <functional>
#include <iostream>
#include <map>
#include <print>
#include <ranges>
#include <stdexcept>
#include <vector>

#include "aoc.hh"

int main() {
    int a;
    std::map<int, int> mapCounts{};

    aoc::begin();

    while (std::cin >> a) {
        ++mapCounts[a];
    }

    std::vector<std::pair<int, int>> v(mapCounts.begin(), mapCounts.end());
    std::ranges::sort(v, [](const auto &l, const auto &r) { return l.second != r.second ? l.second > r.second : l.first < r.first; });
    
    if (v.size() < 3) throw std::runtime_error("Too few inputs");
    
    auto p1 = std::ranges::fold_left(v | std::views::keys | std::views::take(3), 1l, std::multiplies<>{});

    aoc::split();

    auto p2 = std::ranges::fold_left(v | std::views::reverse | std::views::keys | std::views::take(3), 1l, std::multiplies<>{});
    
    aoc::end();

    std::println("p1: {} p2: {}", p1, p2);
    return 0;
}