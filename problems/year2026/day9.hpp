#pragma once

#include "path.hpp"

#include <algorithm>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace std;

namespace day9 {
inline ifstream file{PATH "data/year2026/day9.txt"};
string data{istreambuf_iterator{file}, {}};

auto grid = data | views::split('\n') | ranges::to<vector<string>>();
int len = static_cast<int>(grid.size());

unordered_map<char, int> points{{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};

auto is_blocked(int x, int y, string_view open_pipes) {
    if (x < 0 || y < 0 || x >= len || y >= len)
        return true;
    char c = grid[x][y];
    if (c == '#')
        return true;
    if (c == '.')
        return false;
    return !open_pipes.contains(c);
}

auto remove_val(vector<char>& vec, string_view to_remove) {
    erase_if(vec, [&](int x) { return ranges::contains(to_remove, x); });
}

auto valid_tiles(int i, int j) {
    vector<char> tiles = {'|', '-', 'F', '7', 'L', 'J'};

    if (is_blocked(i - 1, j, "|F7"))
        remove_val(tiles, "|LJ");
    else if (grid[i - 1][j] != '.')
        remove_val(tiles, "-F7");

    if (is_blocked(i + 1, j, "|LJ"))
        remove_val(tiles, "|F7");
    else if (grid[i + 1][j] != '.')
        remove_val(tiles, "-LJ");

    if (is_blocked(i, j - 1, "-FL"))
        remove_val(tiles, "-7J");
    else if (grid[i][j - 1] != '.')
        remove_val(tiles, "|FL");

    if (is_blocked(i, j + 1, "-7J"))
        remove_val(tiles, "-LF");
    else if (grid[i][j + 1] != '.')
        remove_val(tiles, "|7J");

    return tiles;
}

bool parse_grid() {
    bool changed = true;

    while (changed) {
        changed = false;

        for (int i = 0; i < len; i++) {
            for (int j = 0; j < len; j++) {
                if (grid[i][j] == '.') {
                    auto tiles = valid_tiles(i, j);
                    if (tiles.empty())
                        return false;

                    if (tiles.size() == 1) {
                        grid[i][j] = tiles[0];
                        changed = true;
                    }
                }
            }
        }
    }

    return true;
}

bool has_premature_loop(int total_traces) {
    vector<char> vis(len * len, 0);

    for (int i = 0; i < len; i++) {
        for (int j = 0; j < len; j++) {
            if (grid[i][j] == '#' || grid[i][j] == '.' || vis[i * len + j])
                continue;

            int r = i, c = j, pr = -1, pc = -1, count = 0;
            while (true) {
                vis[r * len + c] = 1;
                count++;
                pair<int, int> a, b;

                switch (grid[r][c]) {
                case '|':
                    a = {r - 1, c};
                    b = {r + 1, c};
                    break;
                case '-':
                    a = {r, c - 1};
                    b = {r, c + 1};
                    break;
                case 'F':
                    a = {r + 1, c};
                    b = {r, c + 1};
                    break;
                case '7':
                    a = {r + 1, c};
                    b = {r, c - 1};
                    break;
                case 'L':
                    a = {r - 1, c};
                    b = {r, c + 1};
                    break;
                case 'J':
                    a = {r - 1, c};
                    b = {r, c - 1};
                    break;
                default:
                    break;
                }

                auto [nr, nc] = (a.first == pr && a.second == pc) ? b : a;
                if (nr < 0 || nc < 0 || nr >= len || nc >= len || grid[nr][nc] == '.' ||
                    grid[nr][nc] == '#')
                    break;

                pr = r;
                pc = c;
                r = nr;
                c = nc;
                if (r == i && c == j)
                    return count < total_traces;
            }
        }
    }

    return false;
}

auto total_time() {
    long total{};
    for (int i = 0; i < len; i++) {
        for (int j = 0; j < len; j++) {
            total += points[grid[i][j]] * (1 + i + 1000 * j);
        }
    }

    return total;
}

bool solve_part2(int total_traces) {
    auto saved = grid;

    if (!parse_grid() || has_premature_loop(total_traces)) {
        grid = std::move(saved);
        return false;
    }

    int best_i = -1, best_j = -1;
    vector<char> best_tiles;

    for (int i = 0; i < len; i++) {
        for (int j = 0; j < len; j++) {
            if (grid[i][j] == '.') {
                auto tiles = valid_tiles(i, j);
                if (tiles.empty()) {
                    grid = std::move(saved);
                    return false;
                }
                if (best_i == -1 || tiles.size() < best_tiles.size()) {
                    best_i = i;
                    best_j = j;
                    best_tiles = std::move(tiles);
                }
            }
        }
    }

    if (best_i == -1)
        return true;

    for (char c : best_tiles) {
        grid[best_i][best_j] = c;
        if (solve_part2(total_traces))
            return true;
    }

    grid = std::move(saved);
    return false;
}

inline void part1() {
    if (grid.back().empty()) {
        grid.pop_back();
        len--;
    }
    parse_grid();
    println("Part 1: {}", total_time());
}

inline void part2() {
    if (grid.back().empty()) {
        grid.pop_back();
        len--;
    }

    int total_traces = 0;
    for (int i = 0; i < len; i++)
        for (int j = 0; j < len; j++)
            if (grid[i][j] != '#')
                total_traces++;

    solve_part2(total_traces);
    println("Part 2: {}", total_time());
}

} // namespace day9