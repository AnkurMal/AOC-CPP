#pragma once

#include "path.hpp"

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <print>
#include <queue>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

namespace day10 {
inline ifstream file{PATH "data/year2026/day10.txt"};
string data{istreambuf_iterator{file}, {}};

auto spl = data
    | views::split("\n\n"sv)
    | views::transform([](auto&& block) { return block | views::split('\n'); })
    | ranges::to<vector<vector<string>>>();

using Coord = pair<size_t, size_t>;

struct CoordHash {
    size_t operator()(const Coord& c) const noexcept {
        size_t h1 = hash<size_t>{}(c.first);
        size_t h2 = hash<size_t>{}(c.second);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

using State = vector<Coord>;

struct StateHash {
    size_t operator()(const State& s) const noexcept {
        size_t seed = 0;
        CoordHash ch;
        for (const auto& c : s) {
            seed ^= ch(c) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
        return seed;
    }
};

auto bfs(Coord src, vector<string>& grid) {
    queue<Coord> q;
    unordered_map<Coord, int, CoordHash> map;

    vector<vector<int>> arr = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

    q.push(src);
    map[src] = 0;

    while (!q.empty()) {
        auto curr = q.front();
        q.pop();

        for (auto& i : arr) {
            size_t nx = curr.first + i[0];
            size_t ny = curr.second + i[1];

            if (grid[nx][ny] != '#' && !map.contains({nx, ny})) {
                q.emplace(nx, ny);
                map[{nx, ny}] = map[curr] + 1;
            }
        }

        if (grid[curr.first][curr.second] == 'S')
            return map[curr];
    }

    return 0;
}

auto compute_dist_to_S(const vector<string>& grid) {
    size_t rows = grid.size(), cols = grid[0].size();
    vector<vector<int>> dist(rows, vector<int>(cols, 1e9));
    queue<Coord> q;

    for (size_t r = 0; r < rows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            if (grid[r][c] == 'S') {
                dist[r][c] = 0;
                q.emplace(r, c);
            }
        }
    }

    vector<vector<int>> dirs = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        for (auto& d : dirs) {
            size_t nx = x + d[0];
            size_t ny = y + d[1];
            if (grid[nx][ny] != '#' && dist[nx][ny] > dist[x][y] + 1) {
                dist[nx][ny] = dist[x][y] + 1;
                q.emplace(nx, ny);
            }
        }
    }
    return dist;
}

int heuristic(const State& s, const vector<vector<int>>& dist) {
    int max_d = 0;
    for (const auto& [x, y] : s) {
        max_d = max(max_d, dist[x][y]);
    }
    return max_d;
}

auto astar(State src, const vector<string>& grid) {
    auto dist = compute_dist_to_S(grid);

    using Node = tuple<int, int, State>;
    priority_queue<Node, vector<Node>, greater<>> pq;
    unordered_map<State, int, StateHash> best_g;

    ranges::sort(src);
    best_g[src] = 0;
    pq.emplace(heuristic(src, dist), 0, src);

    vector<vector<int>> dirs = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

    while (!pq.empty()) {
        auto [f, g, curr] = pq.top();
        pq.pop();

        if (g > best_g[curr])
            continue;

        if (heuristic(curr, dist) == 0)
            return g;

        for (auto& dir : dirs) {
            State next = curr;
            for (auto& [x, y] : next) {
                size_t nx = x + dir[0];
                size_t ny = y + dir[1];
                if (grid[nx][ny] != '#') {
                    x = nx;
                    y = ny;
                }
            }

            bool changed = true;
            while (changed) {
                changed = false;
                for (size_t i = 0; i < next.size(); ++i) {
                    if (next[i] == curr[i])
                        continue;
                    for (size_t j = 0; j < next.size(); ++j) {
                        if (i != j && next[i] == curr[j] && next[j] == curr[j]) {
                            next[i] = curr[i];
                            changed = true;
                        }
                    }
                }
            }

            ranges::sort(next);
            int ng = g + 1;

            if (!best_g.contains(next) || ng < best_g[next]) {
                best_g[next] = ng;
                int nf = ng + heuristic(next, dist);
                pq.emplace(nf, ng, std::move(next));
            }
        }
    }

    return 0;
}

inline void part1() {
    long prod = 1;

    for (auto& grid : spl) {
        auto c = grid[0].size();
        int sum{};

        for (size_t i = 0; i < c; i++) {
            if (grid[1][i] == '@') {
                sum += bfs({1, i}, grid);
            }
        }

        prod *= sum;
    }

    println("Part 1: {}", prod);
}

inline void part2() {
    long prod = 1;

    for (auto& grid : spl) {
        State start;
        for (size_t r = 0; r < grid.size(); r++) {
            for (size_t c = 0; c < grid[r].size(); c++) {
                if (grid[r][c] == '@') {
                    start.emplace_back(r, c);
                }
            }
        }

        prod *= astar(start, grid);
    }

    println("Part 2: {}", prod);
}

} // namespace day10