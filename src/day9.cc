#include "aoc.hh"
#include "types.hh"

#include <array>
#include <bit>
#include <cassert>
#include <iostream>
#include <iterator>
#include <optional>
#include <print>
#include <string>
#include <utility>
#include <vector>

// type used for bitfields & enums 
using bf = u8;

constexpr bf _CU = 2;
constexpr bf _CR = 4;
constexpr bf _CD = 8;
constexpr bf _CL = 16;
constexpr bf ALL = _CU | _CR | _CD | _CL;

enum class Block : bf {
    NONE = 0,
    UNKNOWN = 1,

    S_NEI = 0xff,

    F_CU = _CU,
    F_CR = _CR,
    F_CD = _CD,
    F_CL = _CL,

    SY = _CU | _CD,
    SX = _CL | _CR,
    RD = _CR | _CD,
    LD = _CL | _CD,
    LU = _CL | _CU,
    RU = _CR | _CU,
};

constexpr bf tou(Block b) {
    return std::to_underlying(b);
}

constexpr std::array<Block, 4> DIRS{Block::F_CU, Block::F_CD, Block::F_CL, Block::F_CR};

constexpr std::array<Block, 256> CHAR_TO_BLOCK = [] {
    std::array<Block, 256> t{};
    t['F'] = Block::RD;
    t['J'] = Block::LU;
    t['7'] = Block::LD;
    t['L'] = Block::RU;
    t['|'] = Block::SY;
    t['-'] = Block::SX;
    t['#'] = Block::NONE;
    t['.'] = Block::UNKNOWN;
    return t;
}();

Block fromChar(char c) {
    return CHAR_TO_BLOCK[u8(c)];
}

char fromBlock(Block b) {
    switch (b) {
    case Block::RD:      return 'F';
    case Block::LU:      return 'J';
    case Block::LD:      return '7';
    case Block::RU:      return 'L';
    case Block::SX:      return '-';
    case Block::SY:      return '|';
    case Block::NONE:    return '#';
    case Block::UNKNOWN: return '.';

    default: return '?';
    }
}

u64 costOf(Block b) {
    switch (b) {
    case Block::SY: return 2;
    case Block::SX: return 3;
    case Block::RD: return 5;
    case Block::LD: return 7;
    case Block::RU: return 11;
    case Block::LU: return 13;

    default: return 0;
    }
}

constexpr Block opposite(Block b) {
    switch (b) {
    case Block::F_CD: return Block::F_CU;
    case Block::F_CU: return Block::F_CD;
    case Block::F_CR: return Block::F_CL;
    case Block::F_CL: return Block::F_CR;
    default:          std::unreachable();
    }
}

struct Edge {
    u32 startCell;
    Block direction;
};

struct State {
    u32 w = 0, h = 0;          // width/height of the real board
    u32 wp = 0, hp = 0;        // w/h with padding (to not boundcheck)
    u32 cells = 0;             // total number of non # cells
    u32 full = 0;              // number of filled cells
    bool partTwo = false;      // are we solving p2?
    std::vector<Block> blocks; // board state
    std::vector<bf> on;        // which directions are 100%
    std::vector<bf> banned;    // which directions are banned
    std::vector<u32> partner;  // cell idx of the other end of the trace
    std::vector<u32> todo;     // cell idx to check
    std::vector<u8> queued;    // is the cell already in todo

    void push(u32 cellIdx) {
        if (queued[cellIdx]) return;
        queued[cellIdx] = 1;
        todo.push_back(cellIdx);
    }

    u32 step(u32 fromIdx, Block dir) const {
        switch (dir) {
        case Block::F_CU: return fromIdx - wp;
        case Block::F_CD: return fromIdx + wp;
        case Block::F_CL: return fromIdx - 1;
        case Block::F_CR: return fromIdx + 1;
        default:          std::unreachable();
        }
    }

    u32 cellDegree(u32 i) const { return std::popcount(on[i]); }

    // hash from norway twice the price, shoutout bladee
    u32 otherside(u32 cellIdx) const { return cellDegree(cellIdx) == 1 ? partner[cellIdx] : cellIdx; }

    bool isEarlyClose() const { return full + 2 != cells; }

    bool setOn(u32 cellIdx, Block dir) {
        u32 j = step(cellIdx, dir);
        if (on[cellIdx] & tou(dir)) return true;
        if (banned[cellIdx] & tou(dir)) return false;
        if (cellDegree(cellIdx) == 2 || cellDegree(j) == 2) return false;

        u32 a = otherside(cellIdx), b = otherside(j);
        if (a == j) {
            if (isEarlyClose()) return false;
        } else {
            partner[a] = b;
            partner[b] = a;
            if (partTwo) {
                push(a);
                push(b);
            }
        }

        on[cellIdx] |= tou(dir);
        on[j] |= tou(opposite(dir));
        for (u32 c : {cellIdx, j}) {
            if (cellDegree(c) == 2) {
                full++;
                blocks[c] = Block(on[c]);
            }
            push(c);
        }
        return true;
    }

    bool ban(u32 cellIdx, Block dir) {
        u32 j = step(cellIdx, dir);
        if (banned[cellIdx] & tou(dir)) return true;
        if (on[cellIdx] & tou(dir)) return false;

        banned[cellIdx] |= tou(dir);
        banned[j] |= tou(opposite(dir));
        push(cellIdx);
        push(j);
        return true;
    }

    bool check(u32 cellIdx) {
        if (blocks[cellIdx] == Block::NONE) return true;

        bf cellOn = on[cellIdx];

        if (partTwo && cellDegree(cellIdx) == 1) {
            for (Block d : DIRS) {
                if (!(~banned[cellIdx] & ~cellOn & tou(d))) continue;
                if (partner[cellIdx] == step(cellIdx, d) && isEarlyClose() && !ban(cellIdx, d)) return false;
            }
        }

        bf avail = ~banned[cellIdx] & ALL;
        if (std::popcount(avail) < 2) return false;

        if (std::popcount(cellOn) == 2) {
            for (Block d : DIRS) {
                if ((avail & ~cellOn & tou(d)) && !ban(cellIdx, d)) return false;
            }
        } else if (std::popcount(avail) == 2) {
            for (Block d : DIRS) {
                if ((avail & ~cellOn & tou(d)) && !setOn(cellIdx, d)) return false;
            }
        }
        return true;
    }

    bool propagate() {
        while (!todo.empty()) {
            u32 i = todo.back();
            todo.pop_back();
            queued[i] = 0;
            if (!check(i)) return false;
        }
        return true;
    }

    void queueAll() {
        for (u32 i = 0; i < blocks.size(); i++) {
            push(i);
        }
    }

    static State parse(std::istream &in) {
        State s;
        std::string input{std::istreambuf_iterator<char>(in), {}};

        s.w = input.find('\n');
        if (s.w == static_cast<u32>(std::string::npos)) s.w = input.size();
        s.h = (input.size() + 1) / (s.w + 1);
        s.wp = s.w + 2;
        s.hp = s.h + 2;

        // alloc
        usize n = s.wp * s.hp;
        s.blocks.assign(n, Block::NONE);
        s.on.assign(n, 0);
        s.banned.assign(n, ALL);
        s.partner.resize(n);
        s.queued.assign(n, 0);
        s.todo.reserve(n);

        // fill in
        for (u32 y = 0; y < s.h; y++) {
            for (u32 x = 0; x < s.w; x++) {
                Block b = fromChar(input[y * (s.w + 1) + x]);
                u32 i = (y + 1) * s.wp + x + 1;
                s.blocks[i] = b;
                if (b != Block::NONE) {
                    s.banned[i] = 0;
                    s.cells++;
                }
            }
        }

        // edge data
        for (u32 i = 0; i < n; i++) {
            s.partner[i] = i;
            Block b = s.blocks[i];
            if (b == Block::NONE) continue;
            for (Block d : DIRS) {
                u32 j = s.step(i, d);
                if (s.blocks[j] == Block::NONE) {
                    s.banned[i] |= tou(d);
                } else if (b == Block::UNKNOWN) {
                } else if (tou(b) & tou(d)) {
                    s.on[i] |= tou(d);
                    s.on[j] |= tou(opposite(d));
                } else {
                    s.banned[i] |= tou(d);
                    s.banned[j] |= tou(opposite(d));
                }
            }
        }

        // fill blocks
        for (u32 i = 0; i < n; i++) {
            if (s.cellDegree(i) == 2) {
                s.full++;
                s.blocks[i] = Block(s.on[i]);
            }
        }

        // calculate partners
        for (u32 i = 0; i < n; i++) {
            if (s.cellDegree(i) != 1 || s.partner[i] != i) continue;
            u32 cur = i;
            Block dir = Block(s.on[i]);
            do {
                cur = s.step(cur, dir);
                dir = Block(s.on[cur] & ~tou(opposite(dir)));
            } while (s.cellDegree(cur) == 2);
            s.partner[i] = cur;
            s.partner[cur] = i;
        }

        return s;
    }

    void print() const {
        for (u32 y = 0; y < hp; y++) {
            for (u32 x = 0; x < wp; x++) {
                std::cout << fromBlock(blocks[y * wp + x]);
            }
            std::cout << std::endl;
        }
    }

    u64 boardCost() const {
        u64 cost = 0;
        for (u32 y = 1; y <= h; y++) {
            for (u32 x = 1; x <= w; x++) {
                cost += costOf(blocks[y * wp + x]) * (1 + (y - 1) + 1000ull * (x - 1));
            }
        }
        return cost;
    }

    std::optional<Edge> pickEdge() const {
        std::optional<Edge> best;
        u32 bestScore = ~0u;

        for (u32 i = 0; i < blocks.size(); i++) {
            bf unknown = ~banned[i] & ~on[i] & ALL;
            if (!unknown) continue;

            u32 score = std::popcount(unknown) + (cellDegree(i) == 1 ? 0 : 4);
            if (score < bestScore) {
                bestScore = score;
                best = Edge{i, Block(1u << std::countr_zero(unknown))};
                if (score <= 2) break;
            }
        }
        return best;
    }

    bool solve() {
        while (true) {
            if (!propagate()) return false;

            std::optional<Edge> e = pickEdge();
            if (!e) return full == cells;

            State copy = *this;
            if (copy.setOn(e->startCell, e->direction) && copy.solve()) {
                *this = std::move(copy);
                return true;
            }
            if (!ban(e->startCell, e->direction)) return false;
        }
    }
};

int main() {
    aoc::begin();

    State s = State::parse(std::cin);

    s.queueAll();
    s.propagate();
    u64 p1 = s.boardCost();

    aoc::split();

    s.partTwo = true;
    s.queueAll();
    s.solve();
    u64 p2 = s.boardCost();

    aoc::end();

    std::println("p1: {} p2: {}", p1, p2);
}
