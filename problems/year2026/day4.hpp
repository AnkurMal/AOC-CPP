#pragma once

#include "path.hpp"

#include <fstream>
#include <print>
#include <string>
#include <string_view>

using namespace std;

namespace day4 {
inline ifstream file{PATH "data/year2026/day4.txt"};

auto answer(string_view data) {
    int len = static_cast<int>(data.size());

    for (int i = 1; i <= len; i++) {
        for (int j = 0; j < i; j++) {
            char curr = '?';

            for (int k = j; k < len; k += i)
                if (data[k] != '?') {
                    if (curr == '?')
                        curr = data[k];
                    else if (curr != data[k])
                        goto do_again;
                }
        }

        return i;

    do_again:
    }

    return 0;
}

inline void part1() {
    string data;
    int sum{};

    while (getline(file, data))
        sum += answer(data);

    println("Part 1: {}", sum);
}

inline void part2() {
    string data, whole{};

    while (getline(file, data))
        whole += data;

    println("Part 2: {}", answer(whole));
}

} // namespace day4