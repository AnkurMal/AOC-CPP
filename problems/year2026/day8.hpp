#pragma once

#include "path.hpp"

#include <cmath>
#include <cstddef>
#include <print>
#include <string>

using namespace std;

namespace day8 {
string seed = "mqgvswdt";
size_t pstart = 1243, plen = 16;

constexpr char char_at(uint64_t idx) {
    const uint64_t L0 = seed.size();
    while (idx >= L0) {
        uint64_t d = idx - L0;
        uint64_t N = (1 + sqrtl(1 + 8 * d)) / 2;
        uint64_t block_start = (N - 1) * N / 2;
        uint64_t offset = d - block_start;
        idx = (2 * N - 2) - offset;
    }
    return seed[idx];
}

std::string solve(uint64_t add = 0) {
    const uint64_t start_idx = (pstart + add) - 1;
    std::string ans;
    ans.reserve(plen);
    for (uint64_t j = 0; j < plen; ++j) {
        ans.push_back(char_at(start_idx + j));
    }
    return ans;
}

inline void part1() {
    println("Part 1: {}", solve());
}

inline void part2() {
    println("Part 2: {}", solve(100000000000000));
}

} // namespace day8