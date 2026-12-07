// ./d3p1simd <size> <infile>
//
// got a time of 9.515µs on N=141 (real aoc input)
//
// Machine:  GCP c4d-standard-2 (2 vCPUs, 7 GB memory)
// OS:       Fedora Linux 45 (Cloud Edition)
// Kernel:   Linux 7.3.6-300.fc45.x86_64 x86_64 GNU/Linux
// Compiler: g++ (GCC) 16.2.1 20261029 (Red Hat 16.2.1-3)
// 
// CPU:      AMD EPYC 9B45 (znver5) (1c2t KVM)
//	           L1d: 48 KiB (1) L1i: 32 KiB (1) 
//	           L2:   1 MiB (1) L3:  32 MiB (1)
//
// Compile flags:  -O3 -march=native -mprefer-vector-width=512 -funroll-loops -falign-loops=32 
//                 -fomit-frame-pointer -fno-plt -fno-math-errno -fno-stack-protector 
//                 -fcf-protection=none -fno-asynchronous-unwind-tables -flto=auto 
//                 -fipa-pta -fno-semantic-interposition -fprofile-use
//
// PGO'd on 100 runs, time is best of 100 runs
//
// send money so I can buy an AVX-512 CPU :sob:

#include "../src/aoc.hh"

#include <array>
#include <cassert>
#include <fcntl.h>
#include <immintrin.h>
#include <print>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>

using usize = std::size_t;
using u64 = uint64_t;
using i32 = int32_t;
using v256 = __m256i;
using v512 = __m512i;
union row256 { u64 parts[4]; v256 vec; };

i32 n = 0;
std::array<row256, 256> rows;

void parse_input(int argc, const char **argv) {
    assert(argc == 3);
    n = strtol(argv[1], nullptr, 10);
    usize fsize = n * (n + 1);

    // close? munmap? nahhh man we gotta go fast
    i32 fd = open(argv[2], O_RDONLY);
    char *file = static_cast<char *>(mmap(nullptr, fsize, PROT_READ, MAP_PRIVATE | MAP_POPULATE, fd, 0));

    // prepare mask for N
    u64 mask[4];
    for (usize i = 0; i < 4; i++) {
        mask[i] = _bzhi_u64(~0ull, std::clamp<i32>(n - 64 * i, 0, 64));
    }

    for (usize i = 0; i < n; i++) {
        // broadcast '#'
        const v512 trees = _mm512_set1_epi8('#');
        for (usize j = 0; j < 4; j++) {
            // load 64B with mask from mmaped file
            v512 bytes = _mm512_maskz_loadu_epi8(mask[j], (file + i * (n + 1)) + j * 64);
            // compare to the '#' vector; this gives us 64 bits of mask as result
            rows[i].parts[j] = _mm512_cmpeq_epi8_mask(bytes, trees);
        }
    }
}

int main(int argc, const char **argv) {
    aoc::begin();
    parse_input(argc, argv);

    const v256 zero = _mm256_setzero_si256();
    const v256 iota = _mm256_setr_epi64x(0, 1, 2, 3);
    const v256 one = _mm256_set1_epi64x(1);
    row256 acc;
    acc.vec = _mm256_setzero_si256();
    for (usize d = 1; d < n; d++) {
        // shift "consts"
        v256 idxLo = _mm256_add_epi64(iota, _mm256_set1_epi64x(d >> 6));
        v256 idxHi = _mm256_add_epi64(idxLo, one);
        v256 shift = _mm256_set1_epi64x(d & 63);

        for (usize i = 0; i + d < n; i++) {
            // find shared trees between line i and line i + d
            v256 common = _mm256_and_si256(rows[i].vec, rows[i + d].vec);
            // make a shifted copy ( common >> d )
            v256 lo = _mm256_permutex2var_epi64(common, idxLo, zero);
            v256 hi = _mm256_permutex2var_epi64(common, idxHi, zero);
            v256 shifted = _mm256_shrdv_epi64(lo, hi, shift);
            // and the common with the shifted copy... this leaves just the topleft verts of squares
            v256 squares = _mm256_and_si256(common, shifted);
            // add to accumulator
            acc.vec = _mm256_add_epi64(acc.vec, _mm256_popcnt_epi64(squares));
        }
    }
    u64 total = acc.parts[0] + acc.parts[1] + acc.parts[2] + acc.parts[3];
    
    aoc::end();
    std::println("p1: {}", total);
    return 0;
}