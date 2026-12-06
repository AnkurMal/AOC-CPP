#pragma once

#include "common.hpp"
#include "path.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <print>
#include <queue>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

namespace day6 {

inline auto load_graph() {
    ifstream file{PATH "data/year2026/day6.txt"};
    string data;
    unordered_map<int, vector<int>> adj;

    while (getline(file, data)) {
        if (data.empty())
            continue;
        auto spl = data | views::split('-') | ranges::to<vector<string>>();
        int node = stoi(spl[0]);

        for (auto&& i : spl[1] | views::split(',')) {
            int x;
            parse_digit(i, x);
            adj[node].push_back(x);
            adj[x].push_back(node);
        }
    }

    for (auto& [k, v] : adj) {
        ranges::sort(v);
        auto r = ranges::unique(v);
        v.erase(r.begin(), r.end());
    }

    return adj;
}

inline auto bfs(const unordered_map<int, vector<int>>& adj, int start) {
    unordered_map<int, int> dist;
    queue<int> q;
    q.push(start);
    dist[start] = 0;

    while (!q.empty()) {
        int c = q.front();
        q.pop();
        for (int nb : adj.at(c)) {
            if (!dist.contains(nb)) {
                dist[nb] = dist[c] + 1;
                q.push(nb);
            }
        }
    }
    return dist;
}

inline void part1() {
    auto adj = load_graph();
    int n = static_cast<int>(round(sqrt(adj.size())));

    for (const auto& [node, _] : adj) {
        auto dist = bfs(adj, node);
        int ecc = ranges::max(dist | views::values);
        if (ecc == n - 1) {
            println("Part 1: {}", node);
            return;
        }
    }
}

inline void part2() {
    auto adj = load_graph();
    int n = static_cast<int>(round(sqrt(adj.size())));

    int c1 = -1;
    for (const auto& [k, v] : adj) {
        if (v.size() == 2) {
            c1 = k;
            break;
        }
    }
    auto d1 = bfs(adj, c1);

    int c2 = -1;
    for (const auto& [k, v] : adj) {
        if (v.size() == 2 && d1[k] == n - 1) {
            c2 = k;
            break;
        }
    }
    auto d2 = bfs(adj, c2);

    unordered_map<int, pair<int, int>> pos;
    for (const auto& [id, a] : d1) {
        int b = d2[id];
        pos[id] = {(a - b + n - 1) / 2, (a + b - (n - 1)) / 2};
    }

    pair<int, int> t1{47, 30}, t2{29, 59}, t3{56, 35};
    for (int sw = 0; sw < 2; sw++)
        for (int sx : {1, -1})
            for (int sy : {1, -1}) {
                auto T = [&](pair<int, int> p) {
                    if (sw)
                        swap(p.first, p.second);
                    return pair{sx * p.first, sy * p.second};
                };

                auto a = T(pos[1]);
                int ox = t1.first - a.first, oy = t1.second - a.second;

                auto at = [&](int id) {
                    auto p = T(pos[id]);
                    return pair{p.first + ox, p.second + oy};
                };

                if (at(2) == t2 && at(3) == t3) {
                    auto r = at(2026);
                    println("Part 2: {},{}", r.first, r.second);
                    return;
                }
            }
}

} // namespace day6
