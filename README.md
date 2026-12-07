# aoc27

mid C++ solutions yay!

## Extras

- a stupidly fast (~20x faster than my normal solution) day 3 part 1 solve with AVX512 (`./extras/d3p1-simd.cc`)

## Times

<!-- bench -->
| day | p1 | p2 | total |
|---|--:|--:|--:|
| day1 | 215.580µs | 30ns | 215.610µs |
| day2 | 10.660µs | 80ns | 10.740µs |
| day3 | 224.220µs | 2.515ms | 2.739ms |
| day4 | 498.841µs | 1.799ms | 2.298ms |
| day5 | 11.840µs | 315.900µs | 327.740µs |
| day6 | 1.501ms | 1.397ms | 2.898ms |
| day7 | 2.446ms | 1.350µs | 2.447ms |
| **total** | 4.908ms | 6.029ms | **10.937ms** |

<sub>host: `melchior.catgirls.si` | cpu: `Ryzen 7 3700X` | compiler: `c++ (GCC) 16.2.1 20260810` | date: `2026-12-07T14:04:15+01:00` | runs: best of 5</sub>
<!-- /bench -->
