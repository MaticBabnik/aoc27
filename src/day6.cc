#include "aoc.hh"
#include "types.hh"

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <map>
#include <print>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct PQM {
    u32 depth;
    u32 node;
};

bool operator<(const PQM &a, const PQM &b) {
    return a.depth > b.depth;
}

u32 gridSize(u32 nNodes) {
    for (int i = 2; (i * i) <= nNodes; ++i) {
        if (i * i == nNodes) return i;
    }
    return 0;
}

void debugCheck(const std::map<u32, std::vector<u32>> &adj) {
    int fullgridsize = gridSize(adj.size());

    assert(fullgridsize != 0);

    u32 nodesByDeg[5]{0, 0, 0, 0, 0};

    for (auto &[k, v] : adj) {
        if (v.size() > 4) throw std::runtime_error("???");
        nodesByDeg[v.size()]++;
    }

    if (nodesByDeg[0] != 0 || nodesByDeg[1] != 0 || nodesByDeg[2] != 4 || nodesByDeg[3] != (4 * (fullgridsize - 2))
        || nodesByDeg[4] != ((fullgridsize - 2) * (fullgridsize - 2))) {
        throw std::runtime_error("Not a full grid");
    }
}

u32 partOne(const std::map<u32, std::vector<u32>> &adj, std::vector<u32> &corners) {
    std::priority_queue<PQM> pq;
    std::map<u32, u32> mindepth;

    for (auto &[k, v] : adj) {
        mindepth[k] = UINT32_MAX;
    }

    for (auto &[k, v] : adj) {
        if (v.size() == 2) {
            pq.push(PQM{0, k});
            mindepth[k] = 0;
            corners.push_back(k);
        }
    }

    while (!pq.empty()) {
        auto top = pq.top();
        pq.pop();

        for (auto &neigh : adj.at(top.node)) {
            if (top.depth + 1 < mindepth[neigh]) {
                mindepth[neigh] = top.depth + 1;
                pq.push(PQM{top.depth + 1, neigh});
            }
        }
    }

    u32 maxdepthn = 0, maxdepthid = 0;

    for (auto &[k, v] : mindepth) {
        if (v > maxdepthn && v != UINT32_MAX) {
            maxdepthn = v;
            maxdepthid = k;
        }
    }

    return maxdepthid;
}

struct P2D {
    i32 x, y;

    P2D operator+(const P2D &o) const { return {x + o.x, y + o.y}; }
    P2D operator-(const P2D &o) const { return {x - o.x, y - o.y}; }
    bool operator==(const P2D &o) const = default;
};

struct BfsResult {
    std::map<u32, u32> dist;
    std::map<u32, u32> parent;
};

BfsResult bfs(const std::map<u32, std::vector<u32>> &adj, u32 src) {
    BfsResult r;
    std::queue<u32> q;
    r.dist[src] = 0;
    q.push(src);

    while (!q.empty()) {
        u32 u = q.front();
        q.pop();
        for (u32 v : adj.at(u)) {
            if (r.dist.contains(v)) continue;
            r.dist[v] = r.dist[u] + 1;
            r.parent[v] = u;
            q.push(v);
        }
    }
    return r;
}

std::vector<u32> pathTo(const BfsResult &r, u32 src, u32 dst) {
    std::vector<u32> path{dst};
    while (path.back() != src) path.push_back(r.parent.at(path.back()));
    std::reverse(path.begin(), path.end());
    return path;
}

u32 commonNeighbour(const std::map<u32, std::vector<u32>> &adj, u32 a, u32 b, u32 exclude) {
    for (u32 na : adj.at(a)) {
        if (na == exclude) continue;
        for (u32 nb : adj.at(b)) {
            if (na == nb) return na;
        }
    }
    throw std::runtime_error("no common neighbour");
}

P2D transform(P2D p, u32 c) {
    if (c & 4) std::swap(p.x, p.y);
    if (c & 1) p.x = -p.x;
    if (c & 2) p.y = -p.y;
    return p;
}

int main() {
    std::string tmp;
    std::map<u32, std::vector<u32>> adj;
    aoc::begin();

    auto edge = [&adj](u32 a, u32 b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
    };

    while (std::getline(std::cin, tmp)) {
        if (tmp.empty()) break;

        auto dash = tmp.find('-');
        if (dash == std::string::npos) continue;
        u32 a = std::stoi(tmp.substr(0, dash));

        usize oldpos = dash + 1;
        for (;;) {
            usize pos = tmp.find(',', oldpos);
            if (pos == std::string::npos) {
                u32 b = std::stoi(tmp.substr(oldpos));
                edge(a, b);
                break;
            }
            u32 b = std::stoi(tmp.substr(oldpos, pos - oldpos));
            edge(a, b);
            oldpos = pos + 1;
        }
    }

    if (aoc::debug) debugCheck(adj);

    std::vector<u32> corners; // get's filled with corner nodes by partOne

    u32 center = partOne(adj, corners);

    aoc::split();

    // now this is a goofy one...
    // 0: we know which nodes are corners
    if (corners.size() != 4) throw std::runtime_error("expected 4 corners");
    u32 c0 = corners[0];

    // 1: find the distances between one corner the 3 other (we expect two with size of n)
    //     - the two with the same dist give us our "axes"
    BfsResult fromC0 = bfs(adj, c0);
    std::vector<u32> axisCorners;
    u32 oppositeCorner = 0;
    u32 n = 0;
    for (u32 c : corners) {
        if (c == c0) continue;
        u32 d = fromC0.dist.at(c);
        if (n == 0 || d < n) n = d;
    }
    for (u32 c : corners) {
        if (c == c0) continue;
        if (fromC0.dist.at(c) == n)
            axisCorners.push_back(c);
        else
            oppositeCorner = c;
    }
    if (axisCorners.size() != 2 || fromC0.dist.at(oppositeCorner) != 2 * n) throw std::runtime_error("corners don't form a square");

    // 2: now we can say that 1st corner is 0,0 and the others are n,0 and 0,n and n,n
    std::vector<std::vector<u32>> grid(n + 1, std::vector<u32>(n + 1, 0));
    std::vector<u32> xAxis = pathTo(fromC0, c0, axisCorners[0]);
    std::vector<u32> yAxis = pathTo(fromC0, c0, axisCorners[1]);
    for (u32 i = 0; i <= n; ++i) {
        grid[i][0] = xAxis[i];
        grid[0][i] = yAxis[i];
    }

    // 3: now we can fill in coords by following adjacency
    for (u32 x = 1; x <= n; ++x) {
        for (u32 y = 1; y <= n; ++y) {
            grid[x][y] = commonNeighbour(adj, grid[x - 1][y], grid[x][y - 1], grid[x - 1][y - 1]);
        }
    }
    if (grid[n][n] != oppositeCorner) throw std::runtime_error("grid fill went wrong");

    std::map<u32, P2D> local;
    for (u32 x = 0; x <= n; ++x) {
        for (u32 y = 0; y <= n; ++y) {
            local[grid[x][y]] = {static_cast<i32>(x), static_cast<i32>(y)};
        }
    }
    if (local.size() != adj.size()) throw std::runtime_error("not every node got a coordinate");

    // 4: finally we look up the coords of fixed nodes
    //     - (8 cases: is x flipped * is y flipped * are the axes swapped?)
    //     - once we know the case and offset, we can fix up the coords
    const std::array<std::pair<u32, P2D>, 3> fixed{{
        {1, {47, 30}},
        {2, {29, 59}},
        {3, {56, 35}},
    }};

    u32 foundCase = 8;
    P2D offset{0, 0};
    for (u32 c = 0; c < 8 && foundCase == 8; ++c) {
        P2D off = fixed[0].second - transform(local.at(fixed[0].first), c);
        bool ok = true;
        for (auto &[id, want] : fixed) {
            if (transform(local.at(id), c) + off != want) ok = false;
        }
        if (ok) {
            foundCase = c;
            offset = off;
        }
    }
    if (foundCase == 8) throw std::runtime_error("no case matches the fixed nodes");

    std::map<u32, P2D> coords;
    for (auto &[id, p] : local) coords[id] = transform(p, foundCase) + offset;
    // win
    P2D answer = coords.at(2026);

    aoc::end();
    std::println("p1: {} p2: {},{}", center, answer.x, answer.y);
    return 0;
}