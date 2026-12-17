#include "graph.hpp"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#define REQUIRE(cond, msg)                                                           \
    do {                                                                             \
        if (!(cond)) {                                                               \
            std::cerr << "[FAIL] " << (msg) << " (" << __FILE__ << ":" << __LINE__  \
                      << ")\n";                                                      \
            std::exit(1);                                                            \
        }                                                                            \
    } while (0)

static void expectThrows(const std::string& path, const std::string& label) {
    bool threw = false;
    try {
        (void)loadDimacs(path);
    } catch (const std::runtime_error&) {
        threw = true;
    }
    REQUIRE(threw, "Expected runtime_error for: " + label);
}

static std::string writeTempFile(const std::string& name, const std::string& content) {
    std::ofstream out(name);
    REQUIRE(static_cast<bool>(out), "Cannot create temp file: " + name);
    out << content;
    out.close();
    return name;
}

static void testInvalidInputs() {
    expectThrows("does_not_exist.col", "missing file");

    const std::string fNoHeader = writeTempFile("tmp_no_header.col", "e 1 2\n");
    const std::string fBadP = writeTempFile("tmp_bad_p.col", "p edge 0 0\n");
    const std::string fBadEdge = writeTempFile("tmp_bad_edge.col", "p edge 3 1\ne 1 4\n");
    const std::string fSelfLoop = writeTempFile("tmp_self_loop.col", "p edge 3 1\ne 2 2\n");
    const std::string fMismatch = writeTempFile("tmp_mismatch.col", "p edge 3 2\ne 1 2\n");

    expectThrows(fNoHeader, "missing p line");
    expectThrows(fBadP, "non-positive n in p line");
    expectThrows(fBadEdge, "out-of-range vertex in edge");
    expectThrows(fSelfLoop, "self-loop edge");
    expectThrows(fMismatch, "m mismatch between p line and actual edges");

    std::remove(fNoHeader.c_str());
    std::remove(fBadP.c_str());
    std::remove(fBadEdge.c_str());
    std::remove(fSelfLoop.c_str());
    std::remove(fMismatch.c_str());

    std::cout << "[PASS] Invalid DIMACS inputs, self-loops, and m mismatches rejected.\n";
}

static void testAllInstances(const std::string& csvPath, const std::string& instDir) {
    std::ifstream in(csvPath);
    REQUIRE(static_cast<bool>(in), "Cannot open " + csvPath);

    std::string line;
    REQUIRE(static_cast<bool>(std::getline(in, line)), "Empty CSV");
    int count = 0;

    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string name, family, nStr, mStr;
        REQUIRE(static_cast<bool>(std::getline(ss, name, ',')), "Missing instance name");
        REQUIRE(static_cast<bool>(std::getline(ss, family, ',')), "Missing family");
        REQUIRE(static_cast<bool>(std::getline(ss, nStr, ',')), "Missing n");
        REQUIRE(static_cast<bool>(std::getline(ss, mStr, ',')), "Missing m");

        int expectedN = std::stoi(nStr);
        int expectedM = std::stoi(mStr);

        Graph g = loadDimacs(instDir + "/" + name + ".col");
        REQUIRE(g.n == expectedN, "Vertex count mismatch for " + name);
        REQUIRE(g.edges() == expectedM, "Edge count mismatch for " + name);

        std::vector<int> valid(g.n);
        std::iota(valid.begin(), valid.end(), 0);
        REQUIRE(isValid(g, valid), "Expected valid coloring for " + name);
        REQUIRE(countColors(valid) == g.n, "Expected distinct color count for " + name);

        std::vector<int> wrongSize(g.n > 0 ? g.n - 1 : 0, 0);
        REQUIRE(!isValid(g, wrongSize), "Expected invalid for wrong size on " + name);

        std::vector<int> negColor = valid;
        negColor[0] = -1;
        REQUIRE(!isValid(g, negColor), "Expected invalid for negative color on " + name);

        if (g.edges() > 0) {
            std::vector<int> conflict(g.n, 0);
            REQUIRE(!isValid(g, conflict), "Expected invalid for conflicting colors on " + name);
        }

        count++;
    }

    REQUIRE(count == 18, "Expected 18 instances, got " + std::to_string(count));
    std::cout << "[PASS] All " << count << " instances loaded and validated.\n";
}

int main() {
    testInvalidInputs();
    testAllInstances("classification.csv", "instances");
    std::cout << "All checks passed (independent of NDEBUG)!\n";
    return 0;
}
