#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <iomanip>

#include "graph.hpp"
#include "greedy.hpp"
#include "graph_list.hpp"
#include "greedy_list.hpp"

using namespace std;
using namespace chrono;

// Store benchmark results
struct Result {
    vector<int> colors;
    double time;
};

// Prevent compiler from removing repeated computations
volatile long long benchmarkSink = 0;

// Benchmark function
template <typename Function>
Result benchmark(Function algorithm, int repetitions = 1000) {

    // Warm-up
    algorithm();

    vector<double> times;
    vector<int> answer;

    // Run 5 trials
    for (int trial = 0; trial < 5; ++trial) {

        auto start = steady_clock::now();

        for (int i = 0; i < repetitions; ++i) {

            answer = algorithm();

            // Calculate checksum
            long long checksum = 0;

            for (int c : answer) {
                checksum += c + 1;
            }

            benchmarkSink = benchmarkSink + checksum;
        }

        auto finish = steady_clock::now();

        double elapsed =
            duration<double, milli>(finish - start).count();

        // Average time per execution in this trial
        times.push_back(elapsed / repetitions);
    }

    // Sort times to calculate median
    sort(times.begin(), times.end());

    return {answer, times[2]};
}

int main() {

    vector<string> files = {
        "myciel3.col",
        "myciel4.col",
        "myciel5.col",
        "myciel6.col",
        "myciel7.col",
        "queen5_5.col",
        "queen6_6.col",
        "queen7_7.col",
        "queen8_8.col",
        "queen9_9.col",
        "rand30_1.col",
        "rand30_5.col",
        "rand60_1.col",
        "rand60_5.col",
        "rand125_1.col",
        "rand125_5.col",
        "rand250_1.col",
        "rand250_5.col"
    };

    ofstream csv("cache_comparison.csv");

    if (!csv.is_open()) {
        cerr << "Error: Cannot create CSV file!\n";
        return 1;
    }

    csv << "Graph,Algorithm,Representation,Colors,Valid,MedianTime_ms\n";

    cout << fixed << setprecision(6);

    for (const string& file : files) {

        try {

            // Load graph using CSR representation
            Graph csr = loadDimacs("instances/" + file);

            // Convert CSR to Adjacency List
            GraphList list = convertToList(csr);

            cout << "\n================================\n";
            cout << "Graph: " << file << "\n";
            cout << "================================\n";

            // 1. Welsh-Powell using CSR
            Result wpCSR = benchmark([&]() {
                return welshPowell(csr);
            });

            // 2. DSatur using CSR
            Result dsCSR = benchmark([&]() {
                return dsatur(csr);
            });

            // 3. Welsh-Powell using Adjacency List
            Result wpList = benchmark([&]() {
                return welshPowellList(list);
            });

            // 4. DSatur using Adjacency List
            Result dsList = benchmark([&]() {
                return dsaturList(list);
            });

            // Save results
            auto save = [&](string algorithm,
                            string representation,
                            const vector<int>& colors,
                            double time,
                            bool valid) {

                int numberOfColors = countColors(colors);

                csv << file << ","
                    << algorithm << ","
                    << representation << ","
                    << numberOfColors << ","
                    << valid << ","
                    << time << "\n";

                cout << algorithm << " | "
                     << representation << " | "
                     << "Colors: " << numberOfColors << " | "
                     << "Valid: " << valid << " | "
                     << "Time: " << time << " ms\n";
            };

            // Validate and save all results
            save(
                "WP",
                "CSR",
                wpCSR.colors,
                wpCSR.time,
                isValid(csr, wpCSR.colors)
            );

            save(
                "DSatur",
                "CSR",
                dsCSR.colors,
                dsCSR.time,
                isValid(csr, dsCSR.colors)
            );

            save(
                "WP",
                "AdjacencyList",
                wpList.colors,
                wpList.time,
                isValidList(list, wpList.colors)
            );

            save(
                "DSatur",
                "AdjacencyList",
                dsList.colors,
                dsList.time,
                isValidList(list, dsList.colors)
            );

            csv.flush();
        }

        catch (const exception& e) {

            cerr << "Error in " << file << ": "
                 << e.what() << "\n";
        }
    }

    csv.close();

    cout << "\n================================\n";
    cout << "Benchmark completed!\n";
    cout << "Results saved to cache_comparison.csv\n";
    cout << "================================\n";

    return 0;
}