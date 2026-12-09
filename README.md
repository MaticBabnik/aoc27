# aoc27

mid C++ solutions yay!

## Extras

- a stupidly fast (~20x faster than my normal solution) day 3 part 1 solve with AVX512 (`./extras/d3p1-simd.cc`)

## Times

<!-- bench -->
| day | p1 | p2 | total |
|---|--:|--:|--:|
| day1 | 215.502µs | 40ns | 215.542µs |
| day2 | 10.960µs | 80ns | 11.040µs |
| day3 | 254.501µs | 2.563ms | 2.817ms |
| day4 | 515.423µs | 2.040ms | 2.556ms |
| day5 | 11.870µs | 310.862µs | 322.732µs |
| day6 | 1.520ms | 1.381ms | 2.901ms |
| day7 | 2.404ms | 1.200µs | 2.405ms |
| day8 | 6.460µs | 930ns | 7.390µs |
| day9 | 918.184µs | 195.361µs | 1.114ms |
| **total** | 5.856ms | 6.493ms | **12.349ms** |

<sub>host: `melchior.catgirls.si` | cpu: `Ryzen 7 3700X` | compiler: `c++ (GCC) 16.2.1 20260810` | date: `2026-12-09T08:58:08+01:00` | runs: best of 5</sub>
<!-- /bench -->
