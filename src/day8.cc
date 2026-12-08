#include "aoc.hh"
#include "types.hh"

#include <cassert>
#include <cmath>
#include <iostream>
#include <print>
#include <string>
#include <string_view>

static inline char pwidx(std::string_view seed, u64 pos) {
    const u64 slen = seed.size();
    while (pos >= slen) {
        const u64 appOff = pos - slen;
        // cursed u64->float->u64, but it's safe for up to ~53ish bits..
        const u64 n = (static_cast<u64>(std::sqrt(static_cast<f64>(8 * appOff + 1))) - 1) / 2;
        const u64 nOff = appOff - n * (n + 1) / 2;
        pos = 2 * n - nOff;
    }
    return seed[pos];
}

int main() {
    std::string seed;
    u64 start, len;

    aoc::begin();
    std::cin.ignore(64, ':') >> seed;
    std::cin.ignore(64, ':') >> start;
    std::cin.ignore(64, ':') >> len;

    std::string pw1(len, '\0');
    for (u64 i = 0; i < len; i++) pw1[i] = pwidx(seed, start - 1 + i);

    aoc::split();

    std::string pw2(len, '\0');
    for (u64 i = 0; i < len; i++) pw2[i] = pwidx(seed, start + 99999999999999ull + i);

    aoc::end();

    std::println("p1: {} p2: {}", pw1, pw2);
}