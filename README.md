# aoc27

mid C++ solutions yay!

## Extras

- a stupidly fast (~20x faster than my normal solution) day 3 part 1 solve with AVX512 (`./extras/d3p1-simd.cc`)

## Times

<!-- bench -->
| day | p1 | p2 | total |
|---|--:|--:|--:|
| day1 | 217.711µs | 30ns | 217.741µs |
| day2 | 11.240µs | 80ns | 11.320µs |
| day3 | 204.091µs | 2.686ms | 2.890ms |
| day4 | 523.710µs | 2.035ms | 2.558ms |
| day5 | 13.520µs | 319.011µs | 332.531µs |
| day6 | 1.618ms | 1.433ms | 3.051ms |
| day7 | 2.193ms | 1.330µs | 2.194ms |
| day8 | 6.770µs | 790ns | 7.560µs |
| day9 | 1.030ms | 201.521µs | 1.232ms |
| **total** | 5.818ms | 6.676ms | **12.494ms** |

<sub>host: `melchior.catgirls.si` | cpu: `Ryzen 7 3700X` | compiler: `c++ (GCC) 16.2.1 20260810` | date: `2026-12-09T08:40:48+01:00` | runs: best of 5</sub>
<!-- /bench -->
