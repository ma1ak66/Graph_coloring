#include <iostream>

#include <fstream>

#include <vector>

#include <string>

#include <chrono>

#include <iomanip>

#include "graph.hpp"

#include "greedy.hpp"

using namespace std;

using namespace chrono;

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

    ofstream csv("greedy_results.csv");

    csv << "Graph,WP_Colors,WP_Valid,WP_Time_ms,"

        << "DSatur_Colors,DSatur_Valid,DSatur_Time_ms\n";

    cout << fixed << setprecision(3);

    for (const string& file : files) {

        try {

            Graph g = loadDimacs("instances/" + file);

            auto startWP = high_resolution_clock::now();

            auto wp = welshPowell(g);

            auto endWP = high_resolution_clock::now();

            double wpTime =

                duration<double, milli>(endWP - startWP).count();

            auto startDS = high_resolution_clock::now();

            auto ds = dsatur(g);

            auto endDS = high_resolution_clock::now();

            double dsTime =

                duration<double, milli>(endDS - startDS).count();

            int wpColors = countColors(wp);

            int dsColors = countColors(ds);

            bool wpValid = isValid(g, wp);

            bool dsValid = isValid(g, ds);

            cout << file << '\n';

            cout << "Welsh-Powell: " << wpColors

                 << " colors, valid = " << wpValid

                 << ", time = " << wpTime << " ms\n";

            cout << "DSatur: " << dsColors

                 << " colors, valid = " << dsValid

                 << ", time = " << dsTime << " ms\n\n";

            csv << file << ","

                << wpColors << ","

                << wpValid << ","

                << wpTime << ","

                << dsColors << ","

                << dsValid << ","

                << dsTime << '\n';

        }

        catch (const exception& e) {

            cout << "Error in " << file << ": "

                 << e.what() << '\n';

        }

    }

    csv.close();

    cout << "Results saved to results.csv\n";

    return 0;

}