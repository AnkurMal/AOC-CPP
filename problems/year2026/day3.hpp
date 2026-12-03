#pragma once

#include "path.hpp"

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iterator>
#include <print>
#include <ranges>
#include <string>
#include <vector>

using namespace std;

namespace day3 {
inline ifstream file{PATH "data/year2026/day3.txt"};
string data{istreambuf_iterator{file}, {}};

inline void part1() {
    auto lines = data | views::split('\n') | ranges::to<vector>();
    int row = static_cast<int>(lines.size() - 1);
    int count{};

    for (int i = 0; i < row; i++) {
        for (int j = 0; j < row; j++) {
            if (lines[i][j] == '#') {
                int lim = min(row - i, row - j);
                for (int s = 1; s <= lim; s++) {
                    if (lines[i][j + s] == '#' && lines[i + s][j] == '#' &&
                        lines[i + s][j + s] == '#') {
                        count++;
                    }
                }
            }
        }
    }

    println("Part 1: {}", count);
}

inline void part2() {
    auto lines = data | views::split('\n') | ranges::to<vector>();
    int row = static_cast<int>(lines.size());
    int count{};

    auto in_bounds = [&](int r, int c) { return r >= 0 && r < row && c >= 0 && c < row; };

    for (int r = 0; r < row; r++) {
        for (int c = 0; c < row; c++) {
            if (lines[r][c] == '#') {
                for (int dr = 0; dr < row; ++dr) {
                    for (int dc = 1; dc < row; ++dc) {
                        int r2 = r + dr, c2 = c + dc;
                        int r3 = r + dr + dc, c3 = c + dc - dr;
                        int r4 = r + dc, c4 = c - dr;

                        if (in_bounds(r2, c2) && in_bounds(r3, c3) && in_bounds(r4, c4)) {
                            if (lines[r2][c2] == '#' && lines[r3][c3] == '#' &&
                                lines[r4][c4] == '#') {
                                ++count;
                            }
                        }
                    }
                }
            }
        }
    }

    println("Part 2: {}", count);
}

} // namespace day3