#include <iostream>
#include "./Model/graph.h"
#include "./startup.h"
#include <filesystem>
#include "./View/interface.h"
#include "functions.h"
#include "View/filesIO.h"

using namespace std;

/**
 * @brief Main function to run the program that manages input processing, routing calculation, and output handling.
 * 
 * This program initializes a graph and loads data from external sources or user input, 
 * allows the user to choose between file input or manual data entry, and depending on the selected mode, 
 * reads GPS data, computes optimal routes using the solver, and outputs results.
 * This program upports file-based output (for file input mode) and console output (for manual input mode)
 * and allows the user to repeat the process or exit the program
 * 
 * @return int 0 for successful completion.
 */

int main() {
    // Create a new graph of integers.
    Graph<int> *G = new Graph<int>();
    string mode;
    loadGraph(G);
    showIntro();

    // solver object used to process and calculate routes.
    functions<int> solver;

    cout << "files input mode or manual (f/m)? ";
    cin >> mode;
    while (mode != "f" && mode != "m") {
        cout << "Invalid input. Please try again." << endl;
        cout << "files input mode or manual (f/m)? ";
        cin >> mode;
    }

    bool lever = true; // Lever to keep the program running

    // Continues until the user chooses to exit
    while (lever) {
        G->removeIgnore(); // Remove ignored vertices and edges from the graph for the next computation.
        gpsInfo<int> info;
        if (mode == "f") {
            info = read_file<int>("../docs/filesIO/input.txt");
        } else {
            info = getGpsInfo<int>();
        }

        solver.solve(G, info);

        if (mode == "f") {
            // If file input mode, write the results to an output file.
            output_file<int>(info, "../docs/filesIO/output.txt", solver.finalResult);
        } else {
            // If manual input mode, print the results to the console
            print_result(info, solver.finalResult);
        }

        if (!restart()) {
            break;
        }
    }

    delete G;
    return 0;
}

