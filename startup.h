#ifndef STARTUP_H
#define STARTUP_H

/**
 * @file startup.h
 * @brief used to read the datasets given and generate a graph from them
 * @version 0.1
 * @date 2025-03-27
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#include <iostream>
#include <vector>
#include "Model/graph.h"
#include <fstream>
#include <sstream>
#include "Model/graph.h"
#include "Model/graph.cpp"
#include "Model/structs.h"

using namespace std;


/**
 * @brief Extracts vertices from a CVS file and adds them to the graph.
 * 
 * This function reads the locations information from a CSV file ("Locations.csv") and adds vertices that represent these locations to the graph.
 * The function sets the attributes of the vertex, such as its location name, code, ID, and parking availability.
 * 
 * @param G The graph to which the vertices are added.
 * 
 * @note The program expects the location data to be stored in a file called "Locations.csv" and for it to contain
 * the location name, its id, its code and its parking availability (1 for possible, 0 for impossible)
 * 
 */

template <class T>
void loadVertex(Graph<T> &G) {
    ifstream file("../docs/ex2/Locations.csv");
    if (!file.is_open()) {
        cerr << "Error opening file: " << "../docs/ex2/Locations.csv" << endl;
    }

    string line;
    getline(file, line); //Skip header.

    // Process each line in the CSV file.
    while (getline(file, line)) {
        stringstream linestream(line);
        string location, code;
        int id, parking;

        // Read values from the CSV line.
        getline(linestream, location, ',');
        linestream >> id;
        linestream.ignore(1, ',');  // Skip comma
        getline(linestream, code, ',');
        linestream >> parking;

        G.addVertex(id);

        // Find the vertex to set its attributes
        Vertex<T> *v = G.findVertex(id);
        if (v) {
            v->setCode(code);
            v->setLocation(location);
            v->setParking(parking);
        }
    }
}

/**
 * @brief Extracts edges from a CVS file and adds them to the graph.
 * 
 * This function reads the distances information between locations from a CSV file ("Distances.csv") and adds edges that represent these distances to the graph.
 * The edges are bidirectional and the function sets their attributes, such as the locations names, the driving time and the walking time.
 * 
 * @param G The graph to which the vertices are added.
 * 
 * @note The program expects the distances data to be stored in a file called "Distances.csv" and for it to contain
 * the location1 name, the location2 name, the driving time and the walking time. Both the driving and walking times are set in minutes and if they
 * represented by a X it means that there is no time for that case.
 
 */

template <class T>
void loadEdges(Graph<T> &G) {
    ifstream file("../docs/ex2/Distances.csv");
    if (!file.is_open()) {
        cerr << "Error opening file: " << "../docs/ex2/Distances.csv" << endl;
    }

    string line;
    getline(file, line);  // Skip header

    // Process each line in the CSV file
    while (getline(file, line)) {
        stringstream linestream(line);
        string loc1, loc2;
        string drivingStr, walkingStr;

        // Read values from the CSV line.
        getline(linestream, loc1, ',');
        getline(linestream, loc2, ',');
        getline(linestream, drivingStr, ',');
        getline(linestream, walkingStr, ',');

        // Replace X with 0.
        if (drivingStr == "X") {
            drivingStr = "0";
        }

        if (walkingStr == "X") {
            walkingStr = "0";
        }

        // Convert to integers.
        int driving = stoi(drivingStr);
        int walking = stoi(walkingStr);

        int l1 = findId(&G, loc1);
        int l2 = findId(&G, loc2);

        // Add the bidirectional edges to the graph
        G.addEdge(l1, l2, driving, walking);
        G.addEdge(l2, l1, driving, walking);
    }
}

/**
 * @brief Loads vertices and edges into the graph.
 * 
 * This function calls `loadVertex` and `loadEdges` to load the graph's vertices (locations) and edges(distances).
 * 
 * @param G The graph to which the vertices are added.
 * 
 * @note The graph is expected to be initialized before calling this function.
 */

template <class T>
void loadGraph(Graph<T> *G) {
    if (G == nullptr) {
        cerr << "Graph pointer is null!" << endl;
    }

    loadVertex(*G);  // Load locations
    loadEdges(*G);   // Load distances
}

/**
 * @brief Finds the ID associated with a location code.
 * 
 * This function searches for the vertice corresponding to a given location code in the graph
 * and returns the id of this corresponding vertice.
 * 
 * 
 * @param G The graph to which the vertices are added.
 * @param code The location code.
 * 
 * @return T the ID of the vertex associated with the given location code (or -1 if not found).
 */

template <class T>
T findId(Graph<T> *G, string code) {
    for (auto v : G->getVertexSet()) {
        if (v->getCode() == code) {
            return v->getInfo();
        }
    }
    return -1;
}

#endif // STARTUP_H