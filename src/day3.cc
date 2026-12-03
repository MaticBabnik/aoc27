#include "aoc.hh"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <mdspan>
#include <print>
#include <string>
#include <vector>

using usize = std::size_t;
using u32 = uint32_t;
using i32 = int32_t;

// fucking C++ specializes std::vector<bool> lmao
enum Cell : uint8_t { Empty = 0, Tree = 1 };

struct Point {
    i32 x, y;
};

int main() {
    usize n = 140;
    std::vector<std::string> map;
    std::string tmp;

    aoc::begin();

    // read input
    while (std::getline(std::cin, tmp)) {
        if (tmp.size()) {
            n = std::max(n, tmp.capacity());
            map.push_back(tmp);
        }
    }
    const auto h = map.size();
    const auto w = map[0].size();

    // actual data structures
    std::vector<Point> treePos;
    std::vector<Cell> mapTrees(h * w, Empty);
    std::mdspan<Cell, std::dextents<usize, 2>> mapView(mapTrees.data(), h, w);

    // fill em in;
    for (int y = 0; y < map.size(); y++) {
        auto line = map[y];
        usize len = line.size();
        for (int x = 0; x < len; x++) {
            if (line[x] == '#') {
                mapView[y, x] = Tree;
                treePos.emplace_back(x, y);
            }
        }
    }

    usize nSquares1 = 0;
    usize nSquares2 = 0;

    // part 1
    for (usize y = 0; y < h; y++) {
        for (usize x = 0; x < w; x++) {
            if (mapView[y, x]) {
                for (usize x2 = x + 1; x2 < w; x2++) {
                    if (mapView[y, x2]) {
                        auto y2 = y + (x2 - x);
                        if (y2 < h && mapView[y2, x] && mapView[y2, x2]) nSquares1++;
                    }
                }
            }
        }
    }

    aoc::split();
    
    // part 2
    auto hasTree = [w, h, mapView](i32 x, i32 y) {
        if (x < 0 || y < 0) return false;
        if (x >= w || y >= h) return false;
        return mapView[y, x] == Tree;
    };

    usize nTrees = treePos.size();
    for (usize i = 0; i < nTrees; i++) {
        Point ta = treePos[i];
        for (usize j = i + 1; j < nTrees; j++) {
            Point tb = treePos[j];
            if (tb.x <= ta.x) continue;
            i32 dy = tb.y - ta.y;
            i32 dx = tb.x - ta.x;

            if (hasTree(ta.x - dy, ta.y + dx) && hasTree(tb.x - dy, tb.y + dx)) nSquares2++;
        }
    }

    aoc::end();
    std::println("p1: {} p2: {}", nSquares1, nSquares2);
    return 0;
}