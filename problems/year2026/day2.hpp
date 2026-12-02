#pragma once

#include "path.hpp"

#include <fstream>
#include <iterator>
#include <print>
#include <ranges>
#include <unordered_map>

using namespace std;

namespace day2 {
inline ifstream file{PATH "data/year2026/day2.txt"};
string data{istreambuf_iterator{file}, {}};

unordered_map<char, int> color = {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}};

auto dist(char curr, char prev) {
    int val = color[curr] - color[prev];
    if (val <= 0)
        val += 6;

    return val;
}

inline void part1() {
    int distance{};
    char prev = 'r';

    for (auto i : data) {
        distance += dist(i, prev);
        prev = i;
    }

    println("Part 1: {}", distance);
}

inline void part2() {
    int distance{};
    char prev = 'r';

    unordered_map<char, int> count;
    for (auto i : data)
        count[i]++;

    while (!count.empty()) {
        char curr;
        int max{};

        for (auto&& i : count | views::keys) {
            int d = dist(i, prev);
            if (d > max) {
                curr = i;
                max = d;
            }
        }

        distance += max + 6 * (count[curr] - 1);
        prev = curr;
        count.erase(curr);
    }

    println("Part 2: {}", distance);
}

} // namespace day2