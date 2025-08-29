// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team

#ifndef DA_TP_CLASSES_GRAPH
#define DA_TP_CLASSES_GRAPH

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

#include "./vertex.h"
#include "./edge.h"

using namespace std;

template <class T>
class Vertex;

template <class T>
class Edge;

#define INF std::numeric_limits<double>::max()

/********************** Graph  ****************************/

template <class T>
class Graph {
public:
    ~Graph();


    /**
     * @brief Auxiliary function to find a vertex with a given content.
     * @param in The content to search for.
     * @return Pointer to the vertex if found, nullptr otherwise.
     * Complexity O(V)
     */
    Vertex<T> *findVertex(const T &in) const;



    /**
    * @brief Adds a vertex with the given content to the graph.
    * @param in The content of the new vertex.
    * @return True if the vertex was added, false if it already exists.
    * Complexity O(V)
    */
    bool addVertex(const T &in);


    /**
    * @brief Removes a vertex with the given content from the graph.
    *
    * Also removes all incoming and outgoing edges connected to the vertex.
    *
    * @param in The content of the vertex to be removed.
    * @return True if the vertex was removed, false if it does not exist.
    * Complexity O(V + E)
    */
    bool removeVertex(const T &in);

    /**
    * @brief Adds a directed edge to the graph.
    * @param sourc The content of the source vertex.
    * @param dest The content of the destination vertex.
    * @param driving The weight of the edge for driving.
    * @param walking The weight of the edge for walking.
    * @return True if the edge was added, false if the source or destination vertex does not exist.
    * Complexity O(V)
    */
    bool addEdge(const T &sourc, const T &dest, int driving, int walking);


    /**
    * @brief Removes an edge from the graph.
    * @param sourc The content of the source vertex.
    * @param dest The content of the destination vertex.
    * @return True if the edge was removed, false if it does not exist.
    * Complexity O(V + E)
    */
    bool removeEdge(const T &source, const T &dest);


    /**
    * @brief Adds a bidirectional edge between two vertices.
    * @param sourc The content of the first vertex.
    * @param dest The content of the second vertex.
    * @param w The weight of the edge.
    * @return True if the edges were added, false if either vertex does not exist.
    * Complexity O(V)
    */
    bool addBidirectionalEdge(const T &sourc, const T &dest, double w);


    /**
    * @brief Resets the "ignored" flag for all vertices and edges.
    * Complexity O(V + E)
    */
    void removeIgnore();


    /**
    * @brief Gets the number of vertices in the graph.
    * @return The number of vertices.
    * Complexity O(1)
    */
    int getNumVertex() const;
    std::vector<Vertex<T> *> getVertexSet() const;

protected:
    std::vector<Vertex<T> *> vertexSet;    // vertex set

    double ** distMatrix = nullptr;   // dist matrix for Floyd-Warshall
    int **pathMatrix = nullptr;   // path matrix for Floyd-Warshall


    /**
    * @brief Finds the index of a vertex with the given content.
    * @param in The content to search for.
    * @return The index of the vertex, or -1 if not found.
    * Complexity O(V)
    */
    int findVertexIdx(const T &in) const;
};


/**
 * @brief Deletes a dynamically allocated matrix.
 *
 * @param m Pointer to the matrix.
 * @param n Number of rows in the matrix.
 * Complexity O(n²)
 */
void deleteMatrix(int **m, int n);


/**
 * @brief Deletes a dynamically allocated matrix.
 *
 * @param m Pointer to the matrix.
 * @param n Number of rows in the matrix.
 * Complexity O(n²)
 */
void deleteMatrix(double **m, int n);


/**
 * @brief Loads graph data from CSV files.
 * @param locationsFile The file containing the locations.
 * @param distancesFile The file containing the distances.
 * Complexity O(V + E) (depending on the size of the data in the CSVs)
 */
void loadFromCSV(const string &locationsFile, const string &distancesFile);

#endif /* GRAPH */

