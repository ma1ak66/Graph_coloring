#include "greedy.hpp"
#include "tabucol.hpp"
#include <chrono>
#include <cstdio>
// usage: color wp|dsatur|tabu file.col [seed iters L lambda aspiration randomTenure]
int main(int argc, char** argv) {
    if (argc < 3) { std::fprintf(stderr, "usage: color wp|dsatur|tabu file.col\n"); return 1; }
    try {
        std::string a = argv[1];
        if (a != "wp" && a != "dsatur" && a != "tabu") throw std::runtime_error("unknown algorithm");
        Graph g = loadDimacs(argv[2]);
        TabuParams p; unsigned seed = argc > 3 ? std::stoul(argv[3]) : 0;
        if (argc > 4) p.maxIters = std::stol(argv[4]);
        if (argc > 8) { p.L = std::stoi(argv[5]); p.lambda = std::stod(argv[6]); p.aspiration = std::stoi(argv[7]); p.randomTenure = std::stoi(argv[8]); }
        auto t0 = std::chrono::steady_clock::now();
        std::vector<int> c = a == "wp" ? welshPowell(g) : dsatur(g);
        if (a == "tabu") c = tabuSearch(g, c, p, seed);
        double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        if (!isValid(g, c)) throw std::runtime_error("invalid colouring");
        std::printf("%d %.4f\n", countColors(c), ms);
    } catch (const std::exception& e) { std::fprintf(stderr, "%s\n", e.what()); return 1; }
}
