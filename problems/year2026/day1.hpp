#pragma once

#include "path.hpp"

#include <algorithm>
#include <fstream>
#include <functional>
#include <print>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

namespace day1 {
inline ifstream file{PATH "data/year2026/day1.txt"};

inline void answer(bool part1) {
    string data;
    unordered_map<int, int> count;

    while (getline(file, data))
        count[stoi(data)]++;

    auto sorted = count | ranges::to<vector<pair<int, int>>>();
    if (part1)
        ranges::sort(sorted, ranges::greater{}, &std::pair<int, int>::second);
    else
        ranges::sort(sorted, {}, &std::pair<int, int>::second);

    println("Part {}: {}", part1 ? 1 : 2, sorted[0].first * sorted[1].first * sorted[2].first);
}

inline void part1() {
    answer(true);
}

inline void part2() {
    answer(false);
}

} // namespace day1