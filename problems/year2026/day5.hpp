#pragma once

#include "common.hpp"
#include "path.hpp"

#include <array>
#include <print>
#include <string_view>
#include <unordered_set>

using namespace std;

namespace day5 {
array<string_view, 9> data = {"/3", "1->9", "oct", "*5", "2", "0->9", "3", "bksp", "*9"};
unordered_set<int> set;

int digit_count(int n) {
    if (n == 0) {
        return 1;
    }
    int count = 0;
    while (n != 0) {
        n /= 10;
        ++count;
    }
    return count;
}

auto value(int prev, string_view exp) {
    if (exp.length() == 1)
        return prev * 10 + (exp[0] - '0');
    else if (exp[0] == '*' || exp[0] == '/') {
        int num{};
        parse_digit(exp.substr(1), num);
        return (exp[0] == '*') ? prev * num : prev / num;
    } else if (exp[1] == '-') {
        int from = exp[0] - '0', to = exp[3] - '0';
        int ret{}, place = 1;

        if (prev == 0)
            return (from == 0) ? to : 0;
        else
            while (prev > 0) {
                int rem = prev % 10;
                ret += ((rem == from) ? to : rem) * place;
                place *= 10;
                prev /= 10;
            }

        return ret;
    } else if (exp == "oct") {
        int oct = 0;
        for (int p = 1; prev > 0; prev /= 8, p *= 10)
            oct += (prev % 8) * p;

        return oct;
    } else
        return prev / 10;
}

void calculate(int depth, int val = 0, int cd = 0, bool part_1 = true) {
    if (part_1 && depth == cd) {
        return;
    }

    for (auto i : data) {
        int v = value(val, i);
        if (v == 0)
            continue;
        if (!part_1 && v > 9999)
            continue;

        bool inserted = set.insert(v).second;
        if (!part_1 && !inserted)
            continue;

        calculate(depth, v, cd + 1, part_1);
    }
}

inline void part1() {
    calculate(3);
    int sum = 0;

    for (auto i : set)
        sum += i;
    println("Part 1: {}", sum);
}

inline void part2() {
    calculate(0, 0, 0, false);
    long long sum = 0;

    for (auto i : set)
        sum += i;
    println("Part 1: {}", sum);
}

} // namespace day5