#pragma once

#include "graph.hpp"
#include <vector>
#include <algorithm>
#include <numeric>
#include <stdexcept>

inline std::vector<int> welshPowell(const Graph& g) {

    std::vector<int> order(g.n);

    std::iota(order.begin(), order.end(), 0);

    std::sort(order.begin(), order.end(),

        [&](int a, int b) {

            return g.degree(a) > g.degree(b);

        });

    std::vector<int> color(g.n, -1);

    int currentColor = 0;

    for (int v : order) {

        if (color[v] != -1) continue;

        color[v] = currentColor;

        for (int u : order) {

            if (color[u] != -1) continue;

            bool available = true;

            for (const int* p = g.begin(u); p != g.end(u); ++p) {

                if (color[*p] == currentColor) {

                    available = false;

                    break;

                }

            }

            if (available) {

                color[u] = currentColor;

            }

        }

        currentColor++;

    }

    return color;

}

inline std::vector<int> dsatur(const Graph& g) {

    std::vector<int> color(g.n, -1);

    std::vector<int> saturation(g.n, 0);

    std::vector<int> degree(g.n);

    for (int v = 0; v < g.n; ++v) {

        degree[v] = g.degree(v);

    }

    int colored = 0;

    while (colored < g.n) {

        int best = -1;

        for (int v = 0; v < g.n; ++v) {

            if (color[v] != -1) continue;

            if (best == -1 ||

                saturation[v] > saturation[best] ||

                (saturation[v] == saturation[best] &&

                 degree[v] > degree[best])) {

                best = v;

            }

        }

        std::vector<bool> used(g.n, false);

        for (const int* p = g.begin(best); p != g.end(best); ++p) {

            if (color[*p] != -1) {

                used[color[*p]] = true;

            }

        }

        int c = 0;

        while (c < g.n && used[c]) {

            ++c;

        }

        color[best] = c;

        ++colored;

        for (const int* p = g.begin(best); p != g.end(best); ++p) {

            int u = *p;

            if (color[u] == -1) {

                bool alreadySeen = false;

                for (const int* q = g.begin(u); q != g.end(u); ++q) {

                    if (*q != best && color[*q] == c) {   // ignore 'best' itself, it was just coloured c

                        alreadySeen = true;

                        break;

                    }

                }

                if (!alreadySeen) {

                    ++saturation[u];

                }

            }

        }

    }

    return color;

}

