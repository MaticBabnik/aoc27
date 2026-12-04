#include "aoc.hh"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <print>
#include <string>
#include <vector>

using usize = std::size_t;
using u32 = uint32_t;
using i32 = int32_t;

u32 barcode(const std::string &barcode) {
    auto data = barcode.data();
    auto sz = barcode.size();

    for (usize i = 1; i < sz; ++i) {
        bool valid = true;
        std::vector<char> chars(i, '?');
        
        usize j = 0;
        while (valid && j < sz) {
            for (usize k = 0; k < i && ( j + k) <sz; ++k) {
                char cur = data[j + k];
                if (cur == '?') continue;

                if (chars[k] == '?') {
                    chars[k] = cur;
                } else if (chars[k] != cur) {
                    valid = false; 
                    break;
                }
            }
            j+=i;
        }
        if (valid) return i;
    }

    return sz;
}

int main() {
    std::string tmp;
    std::vector<std::string> barcodes;
    aoc::begin();

    // input
    while (std::getline(std::cin, tmp)) {
        if (tmp.size()) {
            barcodes.push_back(tmp);
        }
    }

    // p1
    usize ax = 0;
    for (const auto &c : barcodes) {
        ax += barcode(c);
    }

    aoc::split();

    // concat input
    std::string megabarcode;
    for (std::string & s: barcodes) {
        megabarcode += s;
    }
    // lol
    auto s2 = barcode(megabarcode);

    aoc::end();
    std::println("p1: {} p2: {}", ax, s2);
    return 0;
}