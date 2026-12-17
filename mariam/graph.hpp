#pragma once
#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// CSR adjacency: all neighbours are contiguous in memory (cache locality)
struct Graph {
    int n = 0;
    std::vector<int> off, adj;
    int degree(int v) const { return off[v+1] - off[v]; }
    const int* begin(int v) const { return adj.data() + off[v]; }
    const int* end(int v) const { return adj.data() + off[v+1]; }
    int edges() const { return (int)adj.size() / 2; }
};

inline Graph loadDimacs(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open " + path);
    Graph g;
    std::string line;
    std::vector<std::pair<int, int>> e;
    bool header = false;
    int declared_m = 0;

    while (std::getline(in, line)) {
        std::istringstream s(line);
        std::string tag;
        if (!(s >> tag)) continue;

        if (tag == "p") {
            std::string f;
            int m;
            if (header || !(s >> f >> g.n >> m) || g.n <= 0 || m < 0) {
                throw std::runtime_error("bad p line");
            }
            header = true;
            declared_m = m;
        } else if (tag == "e") {
            int u, v;
            if (!header || !(s >> u >> v) || u < 1 || v < 1 || u > g.n || v > g.n) {
                throw std::runtime_error("bad edge: " + line);
            }
            if (u == v) {
                throw std::runtime_error("self-loop not allowed: " + line);
            }
            int a = std::min(u - 1, v - 1);
            int b = std::max(u - 1, v - 1);
            e.push_back({a, b});
            e.push_back({b, a});
        }
    }

    if (!header) throw std::runtime_error("missing p line");

    std::sort(e.begin(), e.end());
    e.erase(std::unique(e.begin(), e.end()), e.end());

    int actual_m = static_cast<int>(e.size()) / 2;
    if (actual_m != declared_m) {
        throw std::runtime_error(
            "edge count mismatch: p declares " + std::to_string(declared_m) +
            " but found " + std::to_string(actual_m)
        );
    }

    g.off.assign(g.n + 1, 0);
    for (const auto& p : e) {
        g.off[p.first + 1]++;
        g.adj.push_back(p.second);
    }
    for (int i = 0; i < g.n; i++) {
        g.off[i + 1] += g.off[i];
    }
    return g;
}

inline int countColors(std::vector<int> c) {
    std::sort(c.begin(), c.end());
    return static_cast<int>(std::unique(c.begin(), c.end()) - c.begin());
}

inline bool isValid(const Graph& g, const std::vector<int>& c) {
    if (static_cast<int>(c.size()) != g.n) return false;
    for (int v = 0; v < g.n; v++) {
        if (c[v] < 0) return false;
        for (const int* u = g.begin(v); u != g.end(v); ++u) {
            if (c[*u] == c[v]) return false;
        }
    }
    return true;
}
