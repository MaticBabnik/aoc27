#ifndef AOC_HH
#define AOC_HH

namespace aoc {

#ifdef NDEBUG
constexpr bool debug = false;
#else
constexpr bool debug = true;
#endif

void begin();
void split();
void end();

} // namespace aoc

#endif