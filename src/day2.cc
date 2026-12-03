#include "aoc.hh"

#include <array>
#include <iostream>
#include <print>
#include <string>
#include <string_view>

constexpr std::string_view WAYPOINTS = "roygbv";
constexpr int N = WAYPOINTS.size();

constexpr int step(int from, int to) {
    return (to - from + N - 1) % N + 1;
}

int main() {
    std::string prog;

    aoc::begin();

    std::getline(std::cin, prog);
    std::array<long, N> counts{};
    long dist1 = 0;
    int cur = 0;
    for (char c : prog) {
        auto target = WAYPOINTS.find(c);
        dist1 += step(cur, target);
        cur = target;
        ++counts[target];
    }

    aoc::split();

    long dist2 = 0;
    cur = 0;
    while (true) {
        dist2 += N * counts[cur];
        counts[cur] = 0;

        int j = N - 1;
        while (j > 0 && !counts[(cur + j) % N]) --j;
        if (j == 0) break;

        cur = (cur + j) % N;
        dist2 += j;
        --counts[cur];
    }
    aoc::end();

    std::println("p1: {} p2: {}", dist1, dist2);
}
