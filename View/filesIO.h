#ifndef FILESIO_H
#define FILESIO_H

/**
 * @file filesIO.h
 * @brief file used to receive data from input.txt and then output on output.txt
 * @version 0.1
 * @date 2025-03-27
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "../Model/structs.h"

using namespace std;


/**
 * @brief Reads input data from a file and loads it into the gpsInfo structure.
 *
 * This function reads a file and extracts information about the routing mode, source, destination,
 * walking time restrictions, and restricted/ignored nodes and edges.
 *
 * The function handles several settings:
 * - Mode: Determines if the route is driving, walking, or both (driving-walking).
 * - Source: The ID of the source location.
 * - Destination: The ID of the destination location.
 * - MaxWalkTime: The maximum allowed walking time (if applicable).
 * - AvoidNodes: A list of nodes to avoid in the route.
 * - AvoidSegments: A list of edge segments to avoid.
 * - IncludeNode: A specific node that must be included in the route.
 *
 * @param file_name The name of the file to read data from.
 *
 * @return gpsInfo<T> structure containing the parsed data from the file.
 *
 * @note The file is expected to contain key-value pairs in the format "Key:Value",
 * where each key corresponds to a different configuration setting.
 */

template <class T>
gpsInfo<T> read_file(const string& file_name) {
    gpsInfo<T> info;
    ifstream in(file_name);

    if (!in.is_open()) {
        cerr << "Error opening file: " << file_name << endl;
        exit(EXIT_FAILURE);
    }
    string line;
    // Process each line of the input file.
    while (getline(in, line)) {
        stringstream linestream(line);
        string left;
        getline(linestream, left, ':'); // Get the key (left part).
        string right;
        getline(linestream, right); // Get the value (right part)


        if (left == "Mode") {
            if (right != "driving" && right != "driving-walking") {
                cerr << "Invalid input!" << endl;
                exit(EXIT_FAILURE);
            } else if (right == "driving-walking") {
                info.mode = "c"; // Driving-walking mode.
            } else {
                info.mode = "a"; // Driving mode.
            }
        }

        else if (left == "Source") {
            int num = stoi(right); // Converts the source to integer.
            if (num <= 0) {
                cerr << "Invalid input!" << endl;
                exit(EXIT_FAILURE);
            }
            info.source = num;
        }
        else if (left == "Destination") {
            int n = stoi(right); // Converts the destination to integer.
            if (n <= 0) {
                cerr << "Invalid input!" << endl;
                exit(EXIT_FAILURE);
            }
            info.destination = n;
        }

        else if (info.mode == "c" && left == "MaxWalkTime") {
            int x = stoi(right); // Converts the MaxWalkTime to integer.
            if (x <= 0) {
                cerr << "Invalid input!" << endl;
                exit(EXIT_FAILURE);
            }
            info.maxWalkingTime = x;
        }

        // Handle restricted nodes and edges
        else if (left == "AvoidNodes") {
            info.restricted = true; // Mark that there are restricted nodes.
            if (!empty(right)) {
                stringstream locations(right);
                string location;
                while (getline(locations, location, ',')) {
                    info.ignoredVertex.push_back(stoi(right)); // Add node id to the ignored list.

                }
            }
        }

        // Process restricted/avoided edge segments
        else if (left == "AvoidSegments") {

            info.restricted = true; // Mark that there are restricted segments.
            stringstream ss(right); // Stream to extract edge pairs.
            char discard;
            int a, b;
            while (ss >> discard >> a >> discard >> b >> discard) {
                if (a <= 0 || b <= 0) {
                    cerr << "Invalid input!" << endl;
                    exit(EXIT_FAILURE);
                }
                info.ignoredEdge.push_back(pair(a, b)); // Add edge pair to the ignored list.
                ss >> discard;
            }
        }

        // Process node that must be included in the route
        else if (left == "IncludeNode") {
            info.restricted = true; // Mark that there is an included node.
            if (!empty(right)) {
                int x = stoi(right); // Convert the include node id to integer.
                if (x <= 0) {
                    cerr << "Invalid input!" << endl;
                    exit(EXIT_FAILURE);
                }
                info.include = x;
            }
        }
    }
    in.close();
    return info;
}

/**
 * @brief Prints a route's information to an output stream.
 *
 * The route is selected based on the given mode and it includes the sequence of location ids
 * and the total time taken for the route.
 *
 * @param route The route information to print.
 * @param out The output stream where the route information will be printed.
 * @param mode The mode of transportation.
 *
 * @return True if the route is successfully printed, otherwise false.
 */

template<class T>
bool printRoute(routeInfo<T> route, ofstream& out, string mode) {
    vector<T> temp; // Temporary vector to hold either the driving or walking route.
    int time; // // Variable to hold the time of the route.

    if (mode == "a") {
        temp = route.driving; // If mode = a use driving route.
        time = route.drivingTime;
    } else {
        temp = route.walking; // If mode = b or mode = c use walking route.
        time = route.walkingTime;
    }
    if (!temp.empty()) {
        bool first = true; // Flag to ensure the first element is printed without a comma.
        for (int x : temp) {
            if (!first) {
                out << "," << x; // If it's not the first element, print a comma.
                continue;
            }
            out << x;
            first = false;
        }
        out << " (" << time << ")" << endl;
        return true;
    }
    out << "none" << endl; // If the route is empty, print "none".
    return false; // Indicate that no valid route was found.
}

/**
 * @brief Writes routing results to an output file.
 *
 * This function prints the results of the routing calculation to a specified file based on
 * the mode and possible restrictions.
 *
 * @param info The gpsInfo object containing the input data.
 * @param filename The name of the file where the results will be written.
 * @param res The final route data, containing all possible routes and their associated times.
 */

template <class T>
void output_file(const gpsInfo<T> info, string filename, const finaldata<T> res) {
    ofstream out(filename); // Open the output file for writing.
    out << "Source: " << info.source << endl;
    out << "Destination: " << info.destination << endl;

    if (info.mode == "a") { // If the mode is driving.
        if (!info.restricted) {
            out << "BestDrivingRoute: ";
            if (!printRoute(res.bestDrivingRoute, out, "a")) return; // Print best driving route.
            out << "AlternativeDrivingRoute: ";
            printRoute(res.alternativeDrivingRoute, out, "a"); // Print alternative driving route.
        }
        else { // If there are restricted routes.
            out << "RestrictedDrivingRoute: ";
            printRoute(res.restrictedDrivingRoute, out, "a"); // Print restricted driving route.
        }
    } else { // If the mode is driving-walking
        if (res.ecoRoute.driving.empty() || res.ecoRoute.walking.empty()) {
            out << "Message:No possible route with max. walking time of " << info.maxWalkingTime <<" minutes." << endl;
            out << "DrivingRoute1: ";
            // Print alternative 1 driving and walking routes
            printRoute(res.altEco1, out, "a");
            out << "ParkingNode: " << res.altEco1.parkingId << endl;
            out << "WalkingRoute1: ";
            printRoute(res.altEco1, out, "b");
            out << "TotalTime1: " << res.altEco1.totalTime << endl;

            out << "DrivingRoute2: ";
            // Print alternative 2 driving and walking routes
            printRoute(res.altEco2, out, "a");
            out << "ParkingNode: " << res.altEco2.parkingId << endl;
            out << "WalkingRoute2: ";
            printRoute(res.altEco2, out, "b");
            out << "TotalTime2: " << res.altEco2.totalTime << endl;
        } else { // If a valid eco route exists
            out << "DrivingRoute: ";
            // Print eco driving  and walking routes
            printRoute(res.ecoRoute, out, "a");
            out << "ParkingNode: " << res.ecoRoute.parkingId << endl;
            out << "WalkingRoute: ";
            printRoute(res.ecoRoute, out, "b");
            out << "TotalTime: " << res.ecoRoute.totalTime << endl;
        }
    }

}

#endif //FILESIO_H
