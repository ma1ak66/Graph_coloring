
#pragma once

#include "graph_list.hpp"
#include <vector>
#include <algorithm>
#include <numeric>

inline std::vector<int> welshPowellList(const GraphList& g) {

    std::vector<int> order(g.n);

    std::iota(order.begin(), order.end(), 0);

    std::sort(order.begin(), order.end(),
        [&](int a, int b) {
            return g.degree(a) > g.degree(b);
        });

    std::vector<int> color(g.n, -1);

    int currentColor = 0;

    for (int v : order) {

        if (color[v] != -1) {
            continue;
        }

        color[v] = currentColor;

        for (int u : order) {

            if (color[u] != -1) {
                continue;
            }

            bool available = true;

            for (int neighbor : g.adj[u]) {

                if (color[neighbor] == currentColor) {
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

inline std::vector<int> dsaturList(const GraphList& g) {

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

            if (color[v] != -1) {
                continue;
            }

            if (best == -1 ||
                saturation[v] > saturation[best] ||
                (saturation[v] == saturation[best] &&
                 degree[v] > degree[best])) {

                best = v;
            }
        }

        std::vector<bool> used(g.n, false);

        for (int u : g.adj[best]) {

            if (color[u] != -1) {
                used[color[u]] = true;
            }
        }

        int c = 0;

        while (c < g.n && used[c]) {
            ++c;
        }

        color[best] = c;

        ++colored;

        for (int u : g.adj[best]) {

            if (color[u] == -1) {

                bool alreadySeen = false;

                for (int neighbor : g.adj[u]) {

                    if (color[neighbor] == c) {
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