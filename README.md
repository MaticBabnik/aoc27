# aoc27

mid C++ solutions yay!

## Extras

- a stupidly fast (~20x faster than my normal solution) day 3 part 1 solve with AVX512 (`./extras/d3p1-simd.cc`)

## Times

<!-- bench -->
| day | p1 | p2 | total |
|---|--:|--:|--:|
| day1 | 217.600µs | 30ns | 217.630µs |
| day2 | 10.700µs | 80ns | 10.780µs |
| day3 | 217.291µs | 2.585ms | 2.802ms |
| day4 | 523.161µs | 1.674ms | 2.198ms |
| day5 | 12.660µs | 314.540µs | 327.200µs |
| day6 | 1.494ms | 1.429ms | 2.923ms |
| day7 | 2.314ms | 1.590µs | 2.316ms |
| day8 | 6.470µs | 890ns | 7.360µs |
| **total** | 4.796ms | 6.005ms | **10.801ms** |

<sub>host: `melchior.catgirls.si` | cpu: `Ryzen 7 3700X` | compiler: `c++ (GCC) 16.2.1 20260810` | date: `2026-12-08T17:46:52+01:00` | runs: best of 5</sub>
<!-- /bench -->
