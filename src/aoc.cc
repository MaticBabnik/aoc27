#include "aoc.hh"

#include <chrono>
#include <cstdlib>
#include <format>
#include <ios>
#include <iostream>
#include <print>
#include <string>

namespace aoc {

using clock = std::chrono::steady_clock;

static clock::time_point tBegin;
static clock::time_point tSplit;
static bool hasSplit = false;

static std::string fmt_time(clock::duration d) {
    double ns = std::chrono::duration<double, std::nano>(d).count();
    if (ns < 1e3) return std::format("{:.0f}ns", ns);
    if (ns < 1e6) return std::format("{:.3f}µs", ns / 1e3);
    if (ns < 1e9) return std::format("{:.3f}ms", ns / 1e6);
    return std::format("{:.3f}s", ns / 1e9);
}

void begin() {
    // make io go decently fast
    std::ios::sync_with_stdio(false);

    hasSplit = false;
    tBegin = clock::now();
}

void split() {
    tSplit = clock::now();
    hasSplit = true;
}

static long long ns(clock::duration d) { return std::chrono::duration_cast<std::chrono::nanoseconds>(d).count(); }

void end() {
    auto tEnd = clock::now();
    auto p1 = (hasSplit ? tSplit : tEnd) - tBegin;
    auto p2 = hasSplit ? tEnd - tSplit : clock::duration::zero();
    auto total = tEnd - tBegin;

    // AOC_MACHINE_TIME set: tab-separated nanoseconds "p1<TAB>p2<TAB>total" (p2 = 0 without split)
    if (std::getenv("AOC_MACHINE_TIME")) {
        std::println(std::cerr, "{}\t{}\t{}", ns(p1), ns(p2), ns(total));
        return;
    }
    if (!hasSplit) {
        std::println(std::cerr, "{}", fmt_time(total));
        return;
    }
    std::println(std::cerr, "( {} + {} ) = {}", fmt_time(p1), fmt_time(p2), fmt_time(total));
}

} // namespace aoc
