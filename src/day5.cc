#include "aoc.hh"
#include "types.hh"

#include <array>
#include <cassert>
#include <cctype>
#include <iostream>
#include <print>
#include <string>
#include <utility>
#include <vector>

enum class Op {
    APPEND,
    MUL,
    DIV,
    REPLACE,
    OCT,
};

struct Button {
    Op op;
    u32 o1;
    u32 o2;
};

u32 oct(u32 a) {
    u32 out = 0;
    for (u32 place = 1; a; a >>= 3, place *= 10) out += (a & 7) * place;
    return out;
}

u32 replace(u32 n, u32 a, u32 b) {
    u32 out = 0;
    u32 place = 1;
    do {
        u32 d = n % 10;
        out += (d == a ? b : d) * place;
        place *= 10;
        n /= 10;
    } while (n > 0);
    return out;
}

inline u32 apply(const Button &b, u32 n) {
    switch (b.op) {
    case Op::APPEND:  return n * 10 + b.o1;
    case Op::DIV:     return n / b.o1;
    case Op::MUL:     return n * b.o1;
    case Op::OCT:     return oct(n);
    case Op::REPLACE: return replace(n, b.o1, b.o2);
    }
    std::unreachable();
}

int main() {
    std::string input;
    std::vector<Button> buttons;
    i64 sum1 = 0, sum2 = 0;

    aoc::begin();
    std::getline(std::cin, input);

    usize n = input.length();
    for (i32 i = 0; i < n; i++) {
        char c = input[i];
        if (c != '[') continue;

        i++;
        c = input[i];

        if (c == 'o') {
            assert(input[i + 1] == 'c');
            assert(input[i + 2] == 't');
            assert(input[i + 3] == ']');
            buttons.emplace_back(Op::OCT, 0, 0);
            i += 4;
            continue;
        }

        if (c == 'b') {
            assert(input[i + 1] == 'k');
            assert(input[i + 2] == 's');
            assert(input[i + 3] == 'p');
            assert(input[i + 4] == ']');
            buttons.emplace_back(Op::DIV, 10, 0);
            i += 5;
            continue;
        }

        if (c == '/' || c == '*') {
            char d = input[i + 1];
            assert(isdigit(d));
            assert(input[i + 2] == ']');
            buttons.emplace_back(c == '/' ? Op::DIV : Op::MUL, d - '0', 0);
            i += 3;
            continue;
        }

        if (isdigit(c)) {
            if (input[i + 1] == '-') {
                assert(input[i + 2] == '>');
                char d2 = input[i + 3];
                assert(isdigit(d2));
                assert(input[i + 4] == ']');
                buttons.emplace_back(Op::REPLACE, c - '0', d2 - '0');
                i += 5;
                continue;
            }
            assert(input[i + 1] == ']');

            buttons.emplace_back(Op::APPEND, c - '0', 0);
            i += 2;
            continue;
        }

        assert(false);
    }

    constexpr usize P1_LIMIT = 1000;
    {
        std::array<u8, P1_LIMIT> seen{};
        std::array<u16, P1_LIMIT> todo{};
        usize todoRead = 0, todoEnd = 1;
        seen[0] = 1;

        for (int depth = 0; depth < 3; depth++) {
            usize levelEnd = todoEnd;

            while (todoRead < levelEnd) {
                u32 n = todo[todoRead++];    
                for (const auto &b : buttons) {
                    u32 nw = apply(b, n);
                    if (!seen[nw]) {
                        seen[nw] = 1;
                        todo[todoEnd++] = nw;
                        sum1 += nw;
                    }
                }
            }
        }
    }

    aoc::split();

    constexpr usize P2_LIMIT = 10'000;
    {
        std::array<u8, P2_LIMIT> seen{0};
        std::array<u16, P2_LIMIT> todo{0};
        usize todoRead = 0, todoEnd = 1;
        seen[0] = 1;

        while (todoRead < todoEnd) {
            i32 n = todo[todoRead++];

            for (const auto &b : buttons) {
                i32 nw = apply(b, n);

                if (nw < P2_LIMIT && !seen[nw]) {
                    seen[nw] = 1;
                    todo[todoEnd++] = nw;
                    sum2 += nw;
                }
            }
        }
    }

    aoc::end();
    std::println("p1: {} p2: {}", sum1, sum2);
    return 0;
}