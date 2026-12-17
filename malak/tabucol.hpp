#pragma once
#include "graph.hpp"
#include <climits>
#include <random>
struct TabuParams { long maxIters = 100000; int L = 10; double lambda = 0.6; bool aspiration = true; bool randomTenure = true; };
// Search for a legal k-colouring (Hertz & de Werra; tenure as in Galinier & Hao)
inline bool tabucolK(const Graph& g, int k, std::vector<int>& col, const TabuParams& p, std::mt19937& rng) {
    int n = g.n;
    std::vector<int> gamma((size_t)n * k, 0);      // gamma[v*k+c] = neighbours of v with colour c
    std::vector<long> tabu((size_t)n * k, 0);
    col.resize(n);
    for (int v = 0; v < n; v++) col[v] = rng() % k;
    int f = 0;
    for (int v = 0; v < n; v++)
        for (const int* u = g.begin(v); u != g.end(v); ++u) { gamma[(size_t)v*k + col[*u]]++; if (*u > v && col[*u] == col[v]) f++; }
    int best = f;
    for (long it = 1; it <= p.maxIters && f > 0; it++) {
        int bv = -1, bc = -1, bd = INT_MAX, ties = 0, conflicted = 0;
        for (int v = 0; v < n; v++) {
            int cur = gamma[(size_t)v*k + col[v]];
            if (!cur) continue;
            conflicted++;
            for (int c = 0; c < k; c++) {
                if (c == col[v]) continue;
                int d = gamma[(size_t)v*k + c] - cur;
                bool allowed = tabu[(size_t)v*k + c] < it || (p.aspiration && f + d < best);
                if (!allowed) continue;
                if (d < bd) { bd = d; bv = v; bc = c; ties = 1; }
                else if (d == bd && rng() % ++ties == 0) { bv = v; bc = c; }
            }
        }
        if (bv < 0) continue;                       // every move is tabu
        int old = col[bv];
        int tenure = (p.randomTenure ? (int)(rng() % (p.L + 1)) : p.L) + (int)(p.lambda * conflicted);
        tabu[(size_t)bv*k + old] = it + tenure;
        col[bv] = bc; f += bd; best = std::min(best, f);
        for (const int* u = g.begin(bv); u != g.end(bv); ++u) { gamma[(size_t)*u*k + old]--; gamma[(size_t)*u*k + bc]++; }
    }
    return f == 0;
}
// Start from an upper bound (DSatur) and keep decreasing k while successful
inline std::vector<int> tabuSearch(const Graph& g, std::vector<int> start, const TabuParams& p, unsigned seed) {
    std::mt19937 rng(seed);
    std::vector<int> cand;
    for (int k = countColors(start) - 1; k >= 1; k--) {
        if (!tabucolK(g, k, cand, p, rng)) break;
        start = cand;
    }
    return start;
}
