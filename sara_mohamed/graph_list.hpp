#pragma once

#include "graph.hpp"
#include <vector>

struct GraphList {
    int n = 0;
    std::vector<std::vector<int>> adj;

    int degree(int v) const {
        return (int)adj[v].size();
    }
};

inline GraphList convertToList(const Graph& g) {
    GraphList result;

    result.n = g.n;
    result.adj.resize(g.n);

    for (int v = 0; v < g.n; ++v) {
        for (const int* p = g.begin(v); p != g.end(v); ++p) {
            result.adj[v].push_back(*p);
        }
    }

    return result;
}

inline bool isValidList(
    const GraphList& g,
    const std::vector<int>& colors
) {
    if ((int)colors.size() != g.n) {
        return false;
    }

    for (int v = 0; v < g.n; ++v) {
        if (colors[v] < 0) {
            return false;
        }

        for (int u : g.adj[v]) {
            if (colors[u] == colors[v]) {
                return false;
            }
        }
    }

    return true;
}