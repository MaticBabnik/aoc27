#include "aoc.hh"
#include "types.hh"

#include <cassert>
#include <charconv>
#include <cmath>
#include <iostream>
#include <map>
#include <mdspan>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using Mat = std::mdspan<f64, std::dextents<usize, 2>>;

// A * x_1 = b_x , A * x_2 = b_y
struct System {
    std::vector<f64> data;       // augmented with (x,y), row major
    std::vector<isize> pivotRow; // pivot row per col, free=-1
    Mat m;                       // matrix view over data [A | b_x | b_y]
};

System makeSystem(usize rows, usize cols) {
    System sys{std::vector<f64>(rows * (cols + 2), 0.0), {}, {}};
    sys.m = Mat(sys.data.data(), rows, cols + 2);
    return sys;
}

struct Term {
    u32 id;
    f64 k;
};
struct Eq {
    std::vector<Term> terms;
    i32 x, y;
};

// Gauss-Jordan... they got me doin numericne metode in AoC :sob:
void eliminate(System &sys) {
    constexpr f64 eps = 1e-9;

    Mat m = sys.m;
    usize rows = m.extent(0), cols = m.extent(1), n = cols - 2;
    sys.pivotRow.assign(n, -1);
    usize r = 0;

    for (usize c = 0; c < n && r < rows; ++c) {
        usize best = r;

        for (usize i = r + 1; i < rows; ++i)
            if (std::abs(m[i, c]) > std::abs(m[best, c])) best = i;

        if (std::abs(m[best, c]) < eps) continue; // free

        if (best != r)
            for (usize j = 0; j < cols; ++j) std::swap(m[r, j], m[best, j]);

        f64 inv = 1.0 / m[r, c];
        for (usize j = c; j < cols; ++j) m[r, j] *= inv;

        m[r, c] = 1.0;

        for (usize i = 0; i < rows; ++i) {
            if (i == r) continue;
            f64 f = m[i, c];
            if (std::abs(f) < eps) continue;

            for (usize j = c; j < cols; ++j) m[i, j] -= f * m[r, j];

            m[i, c] = 0.0;
        }
        sys.pivotRow[c] = static_cast<isize>(r++);
    }
}

std::pair<i64, i64> solve(const System &sys, usize p) {
    constexpr f64 eps = 1e-9;
    constexpr std::pair<i64, i64> none{0, 0};

    Mat m = sys.m;
    usize n = m.extent(1) - 2;
    isize pr = sys.pivotRow[p];

    if (pr < 0) return none;
    usize r = static_cast<usize>(pr);
    for (usize c = 0; c < n; ++c)
        if (sys.pivotRow[c] < 0 && std::abs(m[r, c]) > eps) return none; // can't solve rip bozo 
    f64 x = m[r, n], y = m[r, n + 1];
    assert(std::abs(x - std::round(x)) < eps && std::abs(y - std::round(y)) < eps);
    return {std::llround(x), std::llround(y)};
}

std::pair<i32, i32> parseCoords(std::string_view s) {
    auto num = [](std::string_view t) {
        assert(!t.empty());
        bool neg = t[0] == '-';
        if (t[0] == '-' || t[0] == '+') t.remove_prefix(1);
        i32 v = 0;
        std::from_chars(t.data(), t.data() + t.size(), v);
        return neg ? -v : v;
    };
    auto comma = s.find(',');
    assert(comma != std::string_view::npos);
    return {num(s.substr(0, comma)), num(s.substr(comma + 1))};
}

int main() {
    std::map<std::string, u32, std::less<>> ids;
    std::vector<Eq> eqs;
    std::string line;

    auto getId = [&ids](std::string_view s) { return ids.try_emplace(std::string(s), static_cast<u32>(ids.size())).first->second; };

    aoc::begin();

    while (std::getline(std::cin, line)) {
        auto parts = line | std::views::split(' ') | std::ranges::to<std::vector<std::string>>();
        u32 a = getId(parts[0]);

        if (parts[2] == "at") {
            auto [x, y] = parseCoords(parts[3]);
            eqs.push_back({{{a, 1.0}}, x, y});
        } else if (parts[2] == "between") {
            eqs.push_back({{{a, 2.0}, {getId(parts[3]), -1.0}, {getId(parts[5]), -1.0}}, 0, 0});
        } else if (parts[3] == "from") {
            auto [dx, dy] = parseCoords(parts[2]);
            eqs.push_back({{{a, 1.0}, {getId(parts[4]), -1.0}}, dx, dy});
        } else {
            assert(false);
        }
    }

    usize n = ids.size();
    System sys = makeSystem(eqs.size(), n);

    for (auto [r, eq] : std::views::enumerate(eqs)) {
        for (auto [id, k] : eq.terms) sys.m[r, id] += k;
        sys.m[r, n] = eq.x;
        sys.m[r, n + 1] = eq.y;
    }

    eliminate(sys);

    auto [x1, y1] = solve(sys, ids["SHOVEL"]);

    aoc::split();

    auto x = ids.find("X");
    auto [x2, y2] = x != ids.end() ? solve(sys, x->second) : std::pair<i64, i64>{-1, -1};

    aoc::end();

    std::println("p1: {},{} p2: {},{}", x1, y1, x2, y2);
    return 0;
}
